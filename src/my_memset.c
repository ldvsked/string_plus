#include "my_string.h"

void *my_memset(void *str, int c, my_size_t n) {
    unsigned char *s = (unsigned char *)str;
    unsigned char uc = (unsigned char)c;
    my_size_t i = 0;

    while (i < n) {
        s[i] = uc;
        i++;
    }

    return str;
}