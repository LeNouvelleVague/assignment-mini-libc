// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/types.h>
#include <unistd.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>
#define __NR_statx        332
#define AT_FDCWD          -100
#define AT_NO_AUTOMOUNT   0x800
#define STATX_BASIC_STATS 0x000007ff

#define makedev(x, y) ( \
		(((x)&0xfffff000ULL) << 32) | \
	(((x)&0x00000fffULL) << 8) | \
		(((y)&0xffffff00ULL) << 12) | \
	(((y)&0x000000ffULL)) \
	)

/* Structure describing file characteristics as defined in linux/stat.h */
struct statx {
	uint32_t stx_mask;
	uint32_t stx_blksize;
	uint64_t stx_attributes;
	uint32_t stx_nlink;
	uint32_t stx_uid;
	uint32_t stx_gid;
	uint16_t stx_mode;
	uint16_t pad1;
	uint64_t stx_ino;
	uint64_t stx_size;
	uint64_t stx_blocks;
	uint64_t stx_attributes_mask;
	struct {
		int64_t tv_sec;
		uint32_t tv_nsec;
		int32_t pad;
	} stx_atime, stx_btime, stx_ctime, stx_mtime;
	uint32_t stx_rdev_major;
	uint32_t stx_rdev_minor;
	uint32_t stx_dev_major;
	uint32_t stx_dev_minor;
	uint64_t spare[14];
};

int fstatat_statx(int fd, const char *restrict path, struct stat *restrict st, int flag)
{
	struct statx statxbuf;
	int ret;

	/* Call statx syscall */
	ret = syscall(__NR_statx, fd, path, flag | AT_NO_AUTOMOUNT,
				  STATX_BASIC_STATS, &statxbuf);
	if (ret < 0)
		return ret;

	/* Convert statx data to stat structure */
	st->st_dev = makedev(statxbuf.stx_dev_major, statxbuf.stx_dev_minor);
	st->st_ino = statxbuf.stx_ino;
	st->st_mode = statxbuf.stx_mode;
	st->st_nlink = statxbuf.stx_nlink;
	st->st_uid = statxbuf.stx_uid;
	st->st_gid = statxbuf.stx_gid;
	st->st_rdev = makedev(statxbuf.stx_rdev_major, statxbuf.stx_rdev_minor);
	st->st_size = statxbuf.stx_size;
	st->st_blksize = statxbuf.stx_blksize;
	st->st_blocks = statxbuf.stx_blocks;
	st->st_atime = statxbuf.stx_atime.tv_sec;
	st->st_mtime = statxbuf.stx_mtime.tv_sec;
	st->st_ctime = statxbuf.stx_ctime.tv_sec;

	return 0;
}

int fstatat(int fd, const char *restrict path, struct stat *restrict st, int flag)
{
	int ret = fstatat_statx(fd, path, st, flag);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
