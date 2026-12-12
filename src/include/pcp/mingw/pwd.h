#ifndef PCP_MINGW_PWD_H
#define PCP_MINGW_PWD_H

#include <sys/types.h>
#include <stddef.h>

#ifndef _UID_T_DEFINED
#define _UID_T_DEFINED
typedef int uid_t;
#endif

#ifndef _GID_T_DEFINED
#define _GID_T_DEFINED
typedef int gid_t;
#endif

struct passwd {
    char   *pw_name;
    char   *pw_passwd;
    uid_t   pw_uid;
    gid_t   pw_gid;
    char   *pw_gecos;
    char   *pw_dir;
    char   *pw_shell;
};

static inline struct passwd *getpwuid(uid_t uid) { (void)uid; return NULL; }
static inline struct passwd *getpwnam(const char *name) { (void)name; return NULL; }
static inline struct passwd *getpwent(void) { return NULL; }
static inline void setpwent(void) {}
static inline void endpwent(void) {}

#endif /* PCP_MINGW_PWD_H */
