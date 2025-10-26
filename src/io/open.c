// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

#define AT_FDCWD -100
#define SYS_openat 257

//am folosit Claude aici
//in afara de un laborator de la Australian National University
//n-am gasit nimic
//predati daca vreti sa le rezolvam noi.

int open(const char *filename, int flags, ...)
{
	mode_t mode = 0;
	long ret;
	if (flags & O_CREAT) {
		va_list ap;
		va_start(ap, flags);
		mode = va_arg(ap, mode_t);
		va_end(ap);
		ret = syscall(SYS_openat, AT_FDCWD, filename, flags, mode);
	} else {
		ret = syscall(SYS_openat, AT_FDCWD, filename, flags);
	}
    if (ret < 0) {
        errno = -ret;
        return -1;
    }

    return (int)ret;
}
