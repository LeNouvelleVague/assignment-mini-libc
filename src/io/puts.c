#include <unistd.h>
#include "../include/internal/syscall.h"
//nu aveam cum sa scap de eroarea asta

int puts(const char *str) { // NOLINT(build/include_what_you_use)
    int i = 0;
    while (str[i] != '\0') {
        if (write(1, &str[i], 1) != 1)
            return -1;
        i++;
    }
    char newline = '\n';
    if (write(1, &newline, 1) != 1)
        return -1;

    return i;
}
