#ifndef PCP_MINGW_SYS_MMAN_H
#define PCP_MINGW_SYS_MMAN_H

#define MCL_CURRENT 1
#define MCL_FUTURE  2

static inline int mlockall(int flags) { (void)flags; return 0; }
static inline int munlockall(void) { return 0; }

#endif /* PCP_MINGW_SYS_MMAN_H */
