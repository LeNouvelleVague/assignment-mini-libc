// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

#define SYS_fstatat 262
#define AT_FDCWD -100

int stat(const char *restrict path, struct stat *restrict buf)
{
	long ret = syscall(SYS_fstatat, AT_FDCWD, path, buf, 0);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
