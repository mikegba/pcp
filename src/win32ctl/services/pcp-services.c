/*
 * Copyright (C) 2026 Performance Co-Pilot. All Rights Reserved.
 * Copyright (C) 2008-2009 Aconex.  All Rights Reserved.
 * 
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 */
#include "pmapi.h"
#include <wtypes.h>
#include <winnt.h>
#include <winsvc.h>
#include <winuser.h>
#include <io.h>

#ifndef R_OK
#define R_OK 4
#endif

typedef enum {
    PCP_SERVICE_COLLECTORS 		= 0,
    PCP_SERVICE_INFERENCE		= 1,
    PCP_SERVICE_PROXY			= 2,
    NUM_SERVICES
} PCPSERVICE;

VOID  WINAPI pcpCollectorsSetup(DWORD, LPTSTR *);
VOID  WINAPI pcpInferenceSetup(DWORD, LPTSTR *);
VOID  WINAPI pcpProxySetup(DWORD, LPTSTR *);
DWORD WINAPI pcpCollectorsDispatch(DWORD, DWORD, LPVOID, LPVOID);
DWORD WINAPI pcpInferenceDispatch(DWORD, DWORD, LPVOID, LPVOID);
DWORD WINAPI pcpProxyDispatch(DWORD, DWORD, LPVOID, LPVOID);

typedef VOID WINAPI (*SETUPFUNC)(DWORD, LPTSTR *);
typedef DWORD WINAPI (*DISPATCHFUNC)(DWORD, DWORD, LPVOID, LPVOID);

struct {
    TCHAR *			name;
    TCHAR *			script;
    HANDLE			stopEvent;
    SERVICE_STATUS		status;
    SERVICE_STATUS_HANDLE	statusHandle;
    SETUPFUNC			setup;
    DISPATCHFUNC		dispatch;
} services[3] = {
    {	.name		= "pmcd",
	.script		= "pcp",
	.setup		= pcpCollectorsSetup,
	.dispatch	= pcpCollectorsDispatch,
    },
    {	.name		= "pmie",
	.script		= "pmie",
	.setup		= pcpInferenceSetup,
	.dispatch	= pcpInferenceDispatch,
    },
    {	.name		= "pmproxy",
	.script		= "pmproxy",
	.setup		= pcpProxySetup,
	.dispatch	= pcpProxyDispatch,
    },
};

static char pcpdir[MAXPATHLEN+16];	/* PCP_DIR environment variable */
static char pcpconf[MAXPATHLEN+16];	/* PCP_CONF string for putenv */
static char pcpdirenv[MAXPATHLEN+16];	/* PCP_DIR string for putenv */
static char pcppathenv[MAXPATHLEN+32];	/* PATH string for putenv */
static HANDLE childProcess = NULL;
static DWORD childPid = 0;

int
pcpScript(const char *name, const char *action)
{
    char sh_path[MAXPATHLEN];
    char script_path[MAXPATHLEN];
    pmsprintf(sh_path, sizeof(sh_path), "%s\\bin\\sh.exe", pcpdir);
    pmsprintf(script_path, sizeof(script_path), "%s\\etc\\%s", pcpdir, name);

    /* If sh.exe and the shell script exist, run via shell script */
    if (_access(sh_path, R_OK) == 0 && _access(script_path, R_OK) == 0) {
	char s[MAXPATHLEN * 2];
	pmsprintf(s, sizeof(s), "\"%s\" \"%s\" %s", sh_path, script_path, action);
	return system(s);
    }

    /* Native Windows execution fallback */
    if (strcmp(action, "start") == 0) {
	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	char cmdline[MAXPATHLEN];
	const char *bin_name = "pmcd.exe";
	if (strcmp(name, "pmproxy") == 0)
	    bin_name = "pmproxy.exe";
	else if (strcmp(name, "pmie") == 0)
	    bin_name = "pmie.exe";
	else if (strcmp(name, "pcp") == 0 || strcmp(name, "pmcd") == 0)
	    bin_name = "pmcd.exe";

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	pmsprintf(cmdline, sizeof(cmdline), "\"%s\\bin\\%s\"", pcpdir, bin_name);

	if (!CreateProcess(NULL, cmdline, NULL, NULL, FALSE, 0, NULL, pcpdir, &si, &pi)) {
	    return -1;
	}

	childProcess = pi.hProcess;
	childPid = pi.dwProcessId;
	CloseHandle(pi.hThread);
	return 0;
    }
    else if (strcmp(action, "stop") == 0) {
	if (childProcess != NULL) {
	    char evname[64];
	    HANDLE hEv;

	    /* Attempt graceful termination via PCP named event */
	    pmsprintf(evname, sizeof(evname), "PCP/%lu/SIGTERM", (unsigned long)childPid);
	    hEv = OpenEvent(EVENT_MODIFY_STATE, FALSE, TEXT(evname));
	    if (hEv) {
		SetEvent(hEv);
		CloseHandle(hEv);
	    }

	    /* Wait up to 5 seconds for graceful child termination */
	    if (WaitForSingleObject(childProcess, 5000) != WAIT_OBJECT_0) {
		TerminateProcess(childProcess, 1);
		WaitForSingleObject(childProcess, 2000);
	    }
	    CloseHandle(childProcess);
	    childProcess = NULL;
	    childPid = 0;
	}
	return 0;
    }

    return 0;
}

VOID
pcpSetServiceState(PCPSERVICE s, DWORD state, DWORD code, DWORD waitHint)
{
    services[s].status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    services[s].status.dwCurrentState = state;
    services[s].status.dwWin32ExitCode = code;
    services[s].status.dwWaitHint = waitHint;

    if (state == SERVICE_START_PENDING)
	services[s].status.dwControlsAccepted = 0;
    else
	services[s].status.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;

    if ((state == SERVICE_RUNNING) || (state == SERVICE_STOPPED))
	services[s].status.dwCheckPoint = 0;
    else
	services[s].status.dwCheckPoint++;

    /* Report the status of the service to the SCM. */
    SetServiceStatus(services[s].statusHandle, &services[s].status);
}

VOID
pcpServiceMain(DWORD argc, LPTSTR *argv, PCPSERVICE s)
{
    char modpath[MAXPATHLEN];
    char *service = NULL, *basedir = NULL;
    int i;

    /* Match service by argv[0] passed by SCM */
    if (argc > 0 && argv[0] != NULL) {
	service = argv[0];
	for (i = 0; i < NUM_SERVICES; i++) {
	    if (_stricmp(service, services[i].name) == 0 ||
		_stricmp(service, services[i].script) == 0) {
		s = (PCPSERVICE)i;
		break;
	    }
	}
    }
    if (service == NULL)
	service = services[s].name;

    /* Determine PCP base directory */
    if ((basedir = getenv("PCP_DIR")) != NULL && _access(basedir, R_OK) == 0) {
	pmsprintf(pcpdir, sizeof(pcpdir), "%s", basedir);
    } else if (GetModuleFileName(NULL, modpath, sizeof(modpath)) > 0) {
	char *p = strrchr(modpath, '\\');
	if (p) {
	    *p = '\0'; /* Remove executable name */
	    p = strrchr(modpath, '\\');
	    if (p && (_stricmp(p + 1, "bin") == 0)) {
		*p = '\0'; /* Remove \bin to get base directory */
	    }
	}
	pmsprintf(pcpdir, sizeof(pcpdir), "%s", modpath);
    } else {
	pmsprintf(pcpdir, sizeof(pcpdir), "C:\\Program Files\\Performance Co-Pilot");
    }

    pmsprintf(pcpconf, sizeof(pcpconf), "PCP_CONF=%s\\etc\\pcp.conf", pcpdir);
    pmsprintf(pcpdirenv, sizeof(pcpdirenv), "PCP_DIR=%s", pcpdir);
    putenv(pcpconf);
    putenv(pcpdirenv);

    /* Ensure bin directory is in PATH */
    char *curpath = getenv("PATH");
    pmsprintf(pcppathenv, sizeof(pcppathenv), "PATH=%s\\bin;%s", pcpdir, curpath ? curpath : "");
    putenv(pcppathenv);

    services[s].statusHandle = RegisterServiceCtrlHandlerEx(
			service, services[s].dispatch, NULL);
    if (!services[s].statusHandle)
	return;

    pcpSetServiceState(s, SERVICE_START_PENDING, NO_ERROR, 3000);

    /*
     * Create an event. The control handler function signals
     * this event when it receives the stop control code.
     */
    services[s].stopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (!services[s].stopEvent) {
	pcpSetServiceState(s, SERVICE_STOPPED, NO_ERROR, 0);
	return;
    }

    /*
     * Go, go, go... run the start script or native executable for this service.
     */
    if (pcpScript(services[s].script, "start") != 0) {
	pcpSetServiceState(s, SERVICE_STOPPED, NO_ERROR, 0);
	return;
    }

    pcpSetServiceState(s, SERVICE_RUNNING, NO_ERROR, 0);

    /* Wait for either stop event from SCM or unexpected child process termination */
    HANDLE waitHandles[2];
    DWORD waitCount = 1;
    waitHandles[0] = services[s].stopEvent;
    if (childProcess != NULL) {
	waitHandles[1] = childProcess;
	waitCount = 2;
    }

    DWORD waitRes = WaitForMultipleObjects(waitCount, waitHandles, FALSE, INFINITE);
    if (waitRes == WAIT_FAILED) {
	DWORD err = GetLastError();
	if (childProcess != NULL) {
	    CloseHandle(childProcess);
	    childProcess = NULL;
	    childPid = 0;
	}
	pcpSetServiceState(s, SERVICE_STOPPED, err, 0);
	return;
    }
    if (waitRes == WAIT_OBJECT_0 + 1) {
	/* Child process exited unexpectedly */
	DWORD exitCode = 0;
	GetExitCodeProcess(childProcess, &exitCode);
	CloseHandle(childProcess);
	childProcess = NULL;
	childPid = 0;
	pcpSetServiceState(s, SERVICE_STOPPED, exitCode, 0);
	return;
    }

    /* Stop requested via SCM */
    pcpSetServiceState(s, SERVICE_STOP_PENDING, NO_ERROR, 5000);
    pcpScript(services[s].script, "stop");
    pcpSetServiceState(s, SERVICE_STOPPED, NO_ERROR, 0);
}

VOID WINAPI
pcpCollectorsSetup(DWORD argc, LPTSTR *argv)
{
    pcpServiceMain(argc, argv, PCP_SERVICE_COLLECTORS);
}

VOID WINAPI
pcpInferenceSetup(DWORD argc, LPTSTR *argv)
{
    pcpServiceMain(argc, argv, PCP_SERVICE_INFERENCE);
}

VOID WINAPI
pcpProxySetup(DWORD argc, LPTSTR *argv)
{
    pcpServiceMain(argc, argv, PCP_SERVICE_PROXY);
}

DWORD
pcpServiceHandler(DWORD dwControl, DWORD dwEventType,
		 LPVOID lpEventData, LPVOID lpContext, PCPSERVICE s)
{
    switch(dwControl) {
    case SERVICE_CONTROL_STOP:
    case SERVICE_CONTROL_SHUTDOWN:
	services[s].status.dwCurrentState = SERVICE_STOP_PENDING;
	SetServiceStatus(services[s].statusHandle, &services[s].status);
	SetEvent(services[s].stopEvent);
	return NO_ERROR;

    default:
	break;
    }

    /* Send current status (done for most request types) */
    SetServiceStatus(services[s].statusHandle, &services[s].status);
    return NO_ERROR;
}

DWORD WINAPI
pcpCollectorsDispatch(DWORD ctrl, DWORD type, LPVOID data, LPVOID ctxt)
{
    return pcpServiceHandler(ctrl, type, data, ctxt, PCP_SERVICE_COLLECTORS);
}

DWORD WINAPI
pcpInferenceDispatch(DWORD ctrl, DWORD type, LPVOID data, LPVOID ctxt)
{
    return pcpServiceHandler(ctrl, type, data, ctxt, PCP_SERVICE_INFERENCE);
}

DWORD WINAPI
pcpProxyDispatch(DWORD ctrl, DWORD type, LPVOID data, LPVOID ctxt)
{
    return pcpServiceHandler(ctrl, type, data, ctxt, PCP_SERVICE_PROXY);
}

int
main(int argc, char **argv)
{
    SERVICE_TABLE_ENTRY dispatchTable[2];

    pmSetProgname(argv[0]);

    /* setup dispatch table and sentinel */
    dispatchTable[0].lpServiceName = TEXT("");
    dispatchTable[0].lpServiceProc = services[0].setup;
    dispatchTable[1].lpServiceName = NULL;
    dispatchTable[1].lpServiceProc = NULL;

    if (!StartServiceCtrlDispatcher(dispatchTable)) {
	DWORD c = GetLastError();
	fprintf(stderr, "%s: cannot dispatch services (%ld)\n", pmGetProgname(), c);
	if (c == ERROR_FAILED_SERVICE_CONTROLLER_CONNECT)
	    fprintf(stderr, "%s: run as service, not on console\n", pmGetProgname());
	return 1;
    }
    return 0;
}
