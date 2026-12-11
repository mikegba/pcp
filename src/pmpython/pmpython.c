/*
 * Wrapper to execute the version of python(1) defined in the
 * pcp.conf file.
 *
 * Copyright (c) 2016 Ken McDonell.  All Rights Reserved.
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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "pmapi.h"
#include "libpcp.h"

int
main(int argc, char **argv)
{
    char	*python;
    char	*myname;

    python = pmGetConfig("PCP_PYTHON_PROG");
    if (python[0] == '\0') {
#ifdef IS_MINGW
	python = "python3";
#else
	char *altconf = getenv("PCP_CONF");
	char *altdir = getenv("PCP_DIR");
	if (altconf) {
	    if (altdir)
		fprintf(stderr, "%s: PCP_PYTHON_PROG not set in %s/%s\n", argv[0], altdir, altconf);
	    else
		fprintf(stderr, "%s: PCP_PYTHON_PROG not set in %s\n", argv[0], altconf);
	}
	else {
	    if (altdir)
		fprintf(stderr, "%s: PCP_PYTHON_PROG not set in %s/etc/pcp.conf\n", argv[0], altdir);
	    else
		fprintf(stderr, "%s: PCP_PYTHON_PROG not set in /etc/pcp.conf\n", argv[0]);
	}
	return 1;
#endif
    }
    myname = argv[0];
#ifdef IS_MINGW
    {
	__pmExecCtl_t *argp = NULL;
	const char *prog = python;
	int i, sts;

	if (prog[0] == '/' && access(prog, X_OK) != 0) {
	    const char *base = strrchr(prog, '/');
	    if (base && base[1] != '\0')
		prog = base + 1;
	}
	__pmProcessAddArg(&argp, prog);
	for (i = 1; i < argc; i++)
	    __pmProcessAddArg(&argp, argv[i]);
	sts = __pmProcessExec(&argp, PM_EXEC_TOSS_NONE, PM_EXEC_WAIT);
	if (sts < 0 && strcmp(prog, "python") != 0) {
	    argp = NULL;
	    __pmProcessAddArg(&argp, "python");
	    for (i = 1; i < argc; i++)
		__pmProcessAddArg(&argp, argv[i]);
	    sts = __pmProcessExec(&argp, PM_EXEC_TOSS_NONE, PM_EXEC_WAIT);
	}
	if (sts < 0) {
	    fprintf(stderr, "%s: failed to execute %s: %s\n", myname, prog, pmErrStr(sts));
	    return 1;
	}
	return sts;
    }
#else
    argv[0] = python;
    execvp(argv[0], argv);

    /* should not get here */
    fprintf(stderr, "%s: execvp(%s, ...) failed: %s\n", myname, python, strerror(errno));

    return 1;
#endif
}
