#include <time.h>

unsigned int sleep(unsigned int seconds)
{
    struct timespec req = { .tv_sec = seconds, .tv_nsec = 0 };
    struct timespec rem = {0};

    if (nanosleep(&req, &rem) == 0)
        return 0;

    return rem.tv_sec;
}
