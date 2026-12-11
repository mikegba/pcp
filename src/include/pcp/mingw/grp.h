#ifndef PCP_MINGW_GRP_H
#define PCP_MINGW_GRP_H

#include <pwd.h>

struct group {
    char   *gr_name;
    char   *gr_passwd;
    gid_t   gr_gid;
    char  **gr_mem;
};

static inline struct group *getgrgid(gid_t gid) { (void)gid; return NULL; }
static inline struct group *getgrnam(const char *name) { (void)name; return NULL; }
static inline struct group *getgrent(void) { return NULL; }
static inline void setgrent(void) {}
static inline void endgrent(void) {}

#endif /* PCP_MINGW_GRP_H */
