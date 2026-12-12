/*
 * Utility functions for the pipe PMDA.
 *
 * Copyright (c) 2015-2016 Red Hat.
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
#include "libpcp.h"
#include "util.h"
#ifdef HAVE_SYS_WAIT_H
#include <sys/wait.h>
#endif

#define PARENT_END 0			/* parent end of the pipe */
#define CHILD_END 1			/* child end of the pipe */
#define STDOUT_FD 1			/* stdout fd */

int
start_cmd(const char *cmd, const char *usr, pid_t *ppid)
{
    pid_t	child_pid;
    int		i, pipe_fds[2];
#if !defined(HAVE_PIPE2)
    int		sts;
#endif

    if (pmDebugOptions.appl0)
	pmNotifyErr(LOG_INFO, "%s: Trying to run command: %s", __FUNCTION__,
		  cmd);

#ifdef IS_MINGW
    (void)i;
    (void)sts;
    (void)usr;
    pipe_fds[0] = pipe_fds[1] = -1;
    {
	char *argv[4];
	argv[0] = "cmd.exe";
	argv[1] = "/c";
	argv[2] = (char *)cmd;
	argv[3] = NULL;
	child_pid = __pmProcessCreate(argv, &pipe_fds[PARENT_END], &pipe_fds[CHILD_END]);
	if (child_pid < (pid_t)0) {
	    pmNotifyErr(LOG_ERR, "%s: __pmProcessCreate() returned %s", __FUNCTION__,
			pmErrStr((int)child_pid));
	    return -1;
	}
	if (pipe_fds[CHILD_END] >= 0)
	    close(pipe_fds[CHILD_END]);
	if (ppid != NULL)
	    *ppid = child_pid;
	return pipe_fds[PARENT_END];
    }
#else
    /* Create the pipes. */
#if defined(HAVE_PIPE2)
    if ((pipe2(pipe_fds, O_CLOEXEC|O_NONBLOCK)) < 0) {
	pmNotifyErr(LOG_ERR, "%s: pipe2() returned %s", __FUNCTION__,
		      strerror(errno));
	return -1;
    }
#else
    if ((sts = pipe(pipe_fds)) < 0) {
	pmNotifyErr(LOG_ERR, "%s: pipe() returned %s", __FUNCTION__,
		      strerror(errno));
	return -1;
    }

    /* Set the right flags on the pipes. */
    if (fcntl(pipe_fds[PARENT_END], F_SETFL, O_NDELAY) < 0 ||
	fcntl(pipe_fds[CHILD_END], F_SETFL, O_NDELAY) < 0) {
	pmNotifyErr(LOG_ERR, "%s: fcntl() returned %s", __FUNCTION__,
		      strerror(errno));
	return -1;
    }
    if (fcntl(pipe_fds[PARENT_END], F_SETFD, O_CLOEXEC) < 0
	|| fcntl(pipe_fds[CHILD_END], F_SETFD, O_CLOEXEC) < 0) {
	pmNotifyErr(LOG_ERR, "%s: fcntl() returned %s", __FUNCTION__,
		      strerror(errno));
	return -1;
    }
#endif

    /* Create the new process. */
    child_pid = fork();
    if (child_pid == 0) {		/* child process */
	struct timeval	short_delay = { 0, 500 };

	/*
	 * Duplicate our pipe fd onto stdout of the child. Note that
	 * this clears O_CLOEXEC, so the new stdout should stay open
	 * when we call exec().
	 */
	if (pipe_fds[CHILD_END] != STDOUT_FD) {
	    if (dup2(pipe_fds[CHILD_END], STDOUT_FD) < 0) {
		pmNotifyErr(LOG_ERR, "%s: dup2() returned %s", __FUNCTION__,
			      strerror(errno));
		_exit(127);
	    }
	}

	/* Close all other fds. */
	for (i = 0; i <= pipe_fds[CHILD_END]; i++) {
	    if (i != STDOUT_FD)
		close(i);
	}

	/* Switch to user account under which command is to run. */
	pmSetProcessIdentity(usr);

	/*
	 * Insert a short delay to let the PMDA complete other PDU
	 * processing after starting the child and be prepared for
	 * events to arrive.
	 */
	__pmtimevalSleep(short_delay);

	/* Actually run the command. */
	execl("/bin/sh", "sh", "-c", cmd, (char *)NULL);
	_exit(127);
    }
    else if (child_pid > 0) {		/* parent process */
	close(pipe_fds[CHILD_END]);
	if (ppid != NULL)
	    *ppid = child_pid;
    }
    else if (child_pid < 0) {		/* fork error */
	pmNotifyErr(LOG_ERR, "%s: fork() returned %s", __FUNCTION__,
		      strerror(errno));
	close(pipe_fds[PARENT_END]);
	close(pipe_fds[CHILD_END]);
	return -1;
    }

    return pipe_fds[PARENT_END];
#endif
}

int
stop_cmd(pid_t pid)
{
    int		wstatus = 0;

    if (pmDebugOptions.appl0)
	pmNotifyErr(LOG_INFO, "stop_cmd: killing pid %" FMT_PID, pid);

#ifdef IS_MINGW
    if (pid > 0) {
	HANDLE ph = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, (DWORD)pid);
	__pmProcessTerminate(pid, 1);
	if (ph != NULL) {
	    DWORD code = 0;
	    WaitForSingleObject(ph, 5000);
	    if (GetExitCodeProcess(ph, &code))
		wstatus = (int)code;
	    CloseHandle(ph);
	}
    }
    return wstatus;
#else
    pid_t	wait_pid;
    int		sts;

    /* Send the TERM signal. */
    sts = kill(pid, SIGTERM);

    if (pmDebugOptions.appl0)
	pmNotifyErr(LOG_INFO, "stop_cmd: kill returned %d", sts);

    /* Wait for the process to go away. */
    do {
	wait_pid = waitpid(pid, &wstatus, 0);
	wstatus = WIFEXITED(wstatus) ? WEXITSTATUS(wstatus) : 0;
	if (pmDebugOptions.appl0)
	    pmNotifyErr(LOG_INFO, "stop_cmd: waitpid pid=%d, sts=%d",
			    (int)wait_pid, wstatus);
    } while (wait_pid == -1 && errno == EINTR);

    /* Return process exit status. */
    return wstatus;
#endif
}

int
wait_cmd(pid_t pid)
{
    int		wstatus = 0;

    if (pmDebugOptions.appl0)
	pmNotifyErr(LOG_INFO, "wait_cmd: checking pid %" FMT_PID, pid);

#ifdef IS_MINGW
    if (pid <= 0)
	return -1;
    {
	DWORD code = 0;
	if (!GetExitCodeProcess((HANDLE)(intptr_t)pid, &code) || code == STILL_ACTIVE)
	    return -1;
	CloseHandle((HANDLE)(intptr_t)pid);
	wstatus = (int)code;
	return wstatus;
    }
#else
    pid_t	wait_pid;

    /* Check whether the process has gone away. */
    wait_pid = waitpid(pid, &wstatus, WNOHANG);
    wstatus = WIFEXITED(wstatus) ? WEXITSTATUS(wstatus) : 0;

    if (pmDebugOptions.appl0)
	pmNotifyErr(LOG_INFO, "wait_cmd: waitpid pid=%d, sts=%d",
			(int)wait_pid, wstatus);

    /* Return process status. */
    return wait_pid == pid ? wstatus : -1;
#endif
}
