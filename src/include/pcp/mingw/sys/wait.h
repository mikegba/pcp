#ifndef PCP_MINGW_SYS_WAIT_H
#define PCP_MINGW_SYS_WAIT_H

#include <pcp/pmapi.h>

#ifndef WNOHANG
#define WNOHANG 1
#endif
#ifndef WIFEXITED
#define WIFEXITED(s)   1
#define WEXITSTATUS(s) ((s) & 0xff)
#define WIFSIGNALED(s) 0
#define WTERMSIG(s)    0
#define WIFSTOPPED(s)  0
#define WSTOPSIG(s)    0
#endif

static inline pid_t waitpid(pid_t pid, int *status, int options)
{
    (void)pid;
    (void)options;
    if (status)
        *status = 0;
    return -1;
}

static inline pid_t wait(int *status)
{
    if (status)
        *status = 0;
    return -1;
}

#endif /* PCP_MINGW_SYS_WAIT_H */
