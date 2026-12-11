/*
 * Copyright (c) 1997 Silicon Graphics, Inc.  All Rights Reserved.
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
 * 
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

/*
 * the txmon shm segment
 *
 * control comes at the beginning, with index[] expanded to match the
 * number of transaction types (control->n_tx)
 *
 * then follows one stat_t per transaction type, subject to the
 * constraint that each stat_t is hardware cache aligned to avoid
 * anti-social bus traffic
 */

typedef struct {
    int		level;		/* controls stats collection levels */
    int		n_tx;		/* # of tx types */
    int		index[1];	/* will be expanded when allocated */
} control_t;

static control_t	*control;

#define MAXNAMESIZE 20

typedef struct {

    /* managed by txmon PMDA ... do not fiddle with these! */
    char		type[MAXNAMESIZE];	/* tx type name */
    unsigned int	reset_count;	/* tx count @ last reset */

    /* initialized and then read by txmon PMDA, updated by txrecord */
    unsigned int	count;		/* tx count since epoch */
    float		max_time;	/* maximum elapsed time */
    double		sum_time;	/* aggregate elapsed time */
} stat_t;

/* arbitrary shm key */
#define KEY (key_t)0xdeadbeef

#ifdef IS_MINGW
typedef int key_t;
#define IPC_CREAT 01000
#define IPC_RMID  0

static HANDLE _txmon_shm_handle = NULL;

static inline int
shmget(key_t key, size_t size, int shmflg)
{
    char name[64];
    DWORD sz = (DWORD)(size > 0 ? size : 65536);

    pmsprintf(name, sizeof(name), "Local\\PCP_TXMON_%08x", (unsigned int)key);
    if (shmflg & IPC_CREAT) {
	_txmon_shm_handle = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sz, name);
    } else {
	_txmon_shm_handle = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name);
    }
    return (_txmon_shm_handle != NULL) ? 1 : -1;
}

static inline void *
shmat(int shmid, const void *shmaddr, int shmflg)
{
    void *ptr;
    (void)shmid;
    (void)shmaddr;
    (void)shmflg;
    if (_txmon_shm_handle == NULL)
	return (void *)-1;
    ptr = MapViewOfFile(_txmon_shm_handle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    return (ptr != NULL) ? ptr : (void *)-1;
}

static inline int
shmctl(int shmid, int cmd, void *buf)
{
    (void)shmid;
    (void)buf;
    if (cmd == IPC_RMID) {
	if (control != NULL && control != (control_t *)-1) {
	    UnmapViewOfFile(control);
	    control = NULL;
	}
	if (_txmon_shm_handle != NULL) {
	    CloseHandle(_txmon_shm_handle);
	    _txmon_shm_handle = NULL;
	}
    }
    return 0;
}
#endif
