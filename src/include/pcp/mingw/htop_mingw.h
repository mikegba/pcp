#ifndef PCP_MINGW_HTOP_H
#define PCP_MINGW_HTOP_H

#include <pcp/pmapi.h>
#include <pcp/libpcp.h>
#include <pwd.h>
#include <grp.h>
#include <dirent.h>
#include <ctype.h>
#include <wchar.h>
#include <wctype.h>
#include <signal.h>
#include <stdarg.h>

/*
 * MinGW <stdlib.h> defines 'environ' as a macro expanding to (*__p__environ()),
 * which breaks local variables or struct fields named 'environ' (e.g. photoproc.c).
 */
#ifdef environ
#undef environ
#endif

/*
 * Avoid identifier collision between winnt.h's 'typedef wchar_t WCHAR'
 * and htop's pcp/ProcessField.h enum member 'WCHAR = 104'.
 * Since <windows.h> has already been included via <pcp/pmapi.h>,
 * redefining WCHAR here only affects htop's subsequent enum/switch uses.
 */
#define WCHAR HTOP_PROCESS_FIELD_WCHAR

/* Avoid dllimport redeclaration warning in pcp/Platform.h */
#define HAVE_PMTIMEVALTOTIMESPEC 1
#define HAVE_PMTIMESPECTOREAL 1

#ifndef O_NONBLOCK
#define O_NONBLOCK 0
#endif
#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif
#ifndef F_GETFL
#define F_GETFL 3
#define F_SETFL 4
#endif

#undef SIGHUP
#define SIGHUP 1
#undef SIGQUIT
#define SIGQUIT 3
#undef SIGTRAP
#define SIGTRAP 5
#undef SIGBUS
#define SIGBUS 7
#undef SIGKILL
#define SIGKILL 9
#undef SIGUSR1
#define SIGUSR1 10
#undef SIGUSR2
#define SIGUSR2 12
#undef SIGPIPE
#define SIGPIPE 13
#undef SIGALRM
#define SIGALRM 14
#undef SIGSTKFLT
#define SIGSTKFLT 16
#undef SIGCHLD
#define SIGCHLD 17
#undef SIGCONT
#define SIGCONT 18
#undef SIGSTOP
#define SIGSTOP 19
#undef SIGTSTP
#define SIGTSTP 20
#undef SIGTTIN
#define SIGTTIN 21
#undef SIGTTOU
#define SIGTTOU 22
#undef SIGURG
#define SIGURG 23
#undef SIGXCPU
#define SIGXCPU 24
#undef SIGXFSZ
#define SIGXFSZ 25
#undef SIGVTALRM
#define SIGVTALRM 26
#undef SIGPROF
#define SIGPROF 27
#undef SIGWINCH
#define SIGWINCH 28
#undef SIGIO
#define SIGIO 29
#undef SIGPWR
#define SIGPWR 30
#undef SIGSYS
#define SIGSYS 31
#if !defined(NSIG) || (NSIG < 32)
#undef NSIG
#define NSIG 32
#endif

#ifndef SA_RESTART
#define SA_RESTART   0x10000000
#endif
#ifndef SA_NODEFER
#define SA_NODEFER   0x40000000
#endif
#ifndef SA_RESETHAND
#define SA_RESETHAND 0x80000000
#endif

typedef unsigned long sigset_t;

struct sigaction {
    void     (*sa_handler)(int);
    sigset_t   sa_mask;
    int        sa_flags;
};

static inline int sigemptyset(sigset_t *set)
{
    if (set)
        *set = 0;
    return 0;
}

static inline int sigfillset(sigset_t *set)
{
    if (set)
        *set = ~0UL;
    return 0;
}

static inline int sigaddset(sigset_t *set, int signum)
{
    if (set && signum > 0 && signum < 32)
        *set |= (1UL << signum);
    return 0;
}

__declspec(selectany) void (*_pcp_mingw_sigalrm_handler)(int) = NULL;
__declspec(selectany) DWORD _pcp_mingw_alarm_ms = 1000;

static inline int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact)
{
    if (oldact)
        memset(oldact, 0, sizeof(*oldact));
    if (signum == SIGALRM && act)
        _pcp_mingw_sigalrm_handler = act->sa_handler;
    return 0;
}

#define SIG_BLOCK   0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2

static inline int sigprocmask(int how, const sigset_t *set, sigset_t *oldset)
{
    (void)how;
    (void)set;
    if (oldset)
        *oldset = 0;
    return 0;
}

static inline int sigpending(sigset_t *set)
{
    if (set)
        *set = 0;
    return 0;
}

static inline char *strsignal(int sig)
{
    static char buf[32];
    pmsprintf(buf, sizeof(buf), "Signal %d", sig);
    return buf;
}

#ifndef ITIMER_REAL
#define ITIMER_REAL 0
#endif

struct itimerval {
    struct timeval it_interval;
    struct timeval it_value;
};

static inline int setitimer(int which, const struct itimerval *new_val, struct itimerval *old_val)
{
    (void)which;
    if (old_val)
        memset(old_val, 0, sizeof(*old_val));
    if (new_val) {
        DWORD ms = (DWORD)(new_val->it_value.tv_sec * 1000 + new_val->it_value.tv_usec / 1000);
        if (ms > 0)
            _pcp_mingw_alarm_ms = ms;
    }
    return 0;
}

#ifndef _SC_CLK_TCK
#define _SC_CLK_TCK 2
#endif
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE 30
#endif

static inline long sysconf(int name)
{
    if (name == _SC_PAGESIZE)
        return 4096;
    return 100;
}

static inline int getpagesize(void)
{
    return 4096;
}

static inline struct tm *localtime_r(const time_t *timep, struct tm *result)
{
    if (localtime_s(result, timep) == 0)
        return result;
    return NULL;
}

static inline char *pcp_mingw_stpcpy(char *dst, const char *src)
{
    size_t len = strlen(src);
    memcpy(dst, src, len + 1);
    return dst + len;
}
#undef stpcpy
#define stpcpy(dst, src) pcp_mingw_stpcpy((dst), (src))

static inline char *pcp_mingw_strndup(const char *s, size_t n)
{
    size_t len = strnlen(s, n);
    char *p = (char *)malloc(len + 1);
    if (p) {
        memcpy(p, s, len);
        p[len] = '\0';
    }
    return p;
}
#undef strndup
#define strndup(s, n) pcp_mingw_strndup((s), (n))

static inline int vasprintf(char **strp, const char *fmt, va_list ap)
{
    va_list ap_copy;
    int len;
    char *buf;

    va_copy(ap_copy, ap);
    len = _vscprintf(fmt, ap_copy);
    va_end(ap_copy);
    if (len < 0) {
        *strp = NULL;
        return -1;
    }
    buf = (char *)malloc((size_t)len + 1);
    if (!buf) {
        *strp = NULL;
        return -1;
    }
    len = vsnprintf(buf, (size_t)len + 1, fmt, ap);
    *strp = buf;
    return len;
}

static inline int wcwidth(wchar_t c)
{
    if (c == 0)
        return 0;
    if (iswcntrl(c))
        return -1;
    return 1;
}

#define mkdir(path, mode) (mkdir)(path)

static inline unsigned int alarm(unsigned int seconds)
{
    (void)seconds;
    return 0;
}

static inline int pause(void)
{
    Sleep(_pcp_mingw_alarm_ms > 0 ? _pcp_mingw_alarm_ms : 1000);
    if (_pcp_mingw_sigalrm_handler)
        _pcp_mingw_sigalrm_handler(SIGALRM);
    return -1;
}

static inline int dirfd(DIR *dirp)
{
    (void)dirp;
    return -1;
}

static inline int pipe(int fds[2])
{
    return _pipe(fds, 4096, _O_BINARY);
}

static inline int pcp_mingw_fork(void)
{
    errno = ENOSYS;
    return -1;
}
#define fork() pcp_mingw_fork()

static inline int kill(pid_t pid, int sig)
{
    if (sig == 0)
        return __pmProcessExists(pid) ? 0 : -1;
    return (__pmProcessTerminate(pid, 1) == 0) ? 0 : -1;
}

static inline uid_t geteuid(void) { return 0; }
static inline uid_t getuid(void) { return 0; }
static inline gid_t getegid(void) { return 0; }
static inline gid_t getgid(void) { return 0; }
static inline int setresuid(uid_t r, uid_t e, uid_t s) { (void)r; (void)e; (void)s; return 0; }
static inline int setresgid(uid_t r, gid_t e, gid_t s) { (void)r; (void)e; (void)s; return 0; }
static inline int seteuid(uid_t e) { (void)e; return 0; }
static inline int setuid(uid_t u) { (void)u; return 0; }
static inline int setgid(gid_t g) { (void)g; return 0; }

#endif /* PCP_MINGW_HTOP_H */
