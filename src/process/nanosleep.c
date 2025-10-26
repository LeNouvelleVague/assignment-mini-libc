#include <time.h>
#include <errno.h>
#include <unistd.h>

int nanosleep(const struct timespec *req, struct timespec *rem)
{
    if (!req) {
        errno = EINVAL;
        return -1;
    }

    if (req->tv_sec < 0 || req->tv_nsec < 0 || req->tv_nsec >= 1000000000L) {
        errno = EINVAL;
        return -1;
    }

    long ret = syscall(35, req, rem);

    if (ret < 0) {
        errno = -ret;
        return -1;
    }

    return 0;
}
