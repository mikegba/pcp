#ifndef PCP_MINGW_SYS_RESOURCE_H
#define PCP_MINGW_SYS_RESOURCE_H

#define PRIO_PROCESS 0
#define PRIO_PGRP    1
#define PRIO_USER    2
#define RLIMIT_NOFILE 7

typedef unsigned long long rlim_t;

struct rlimit {
    rlim_t rlim_cur;
    rlim_t rlim_max;
};

static inline int getpriority(int which, int who) { (void)which; (void)who; return 0; }
static inline int setpriority(int which, int who, int prio) { (void)which; (void)who; (void)prio; return 0; }
static inline int getrlimit(int resource, struct rlimit *rlp)
{
    (void)resource;
    if (rlp) {
        rlp->rlim_cur = 2048;
        rlp->rlim_max = 2048;
    }
    return 0;
}
static inline int setrlimit(int resource, const struct rlimit *rlp) { (void)resource; (void)rlp; return 0; }

#endif /* PCP_MINGW_SYS_RESOURCE_H */
