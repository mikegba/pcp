#ifndef PCP_MINGW_LANGINFO_H
#define PCP_MINGW_LANGINFO_H

typedef int nl_item;
#define CODESET 1

static inline char *nl_langinfo(nl_item item)
{
    (void)item;
    return (char *)"UTF-8";
}

#endif /* PCP_MINGW_LANGINFO_H */
