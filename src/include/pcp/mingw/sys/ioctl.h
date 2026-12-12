#ifndef PCP_MINGW_SYS_IOCTL_H
#define PCP_MINGW_SYS_IOCTL_H

struct winsize {
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};

#ifndef TIOCGWINSZ
#define TIOCGWINSZ 0x5413
#endif

static inline int ioctl(int fd, unsigned long req, ...)
{
    (void)fd;
    (void)req;
    return -1;
}

#endif /* PCP_MINGW_SYS_IOCTL_H */
