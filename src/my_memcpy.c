#include "my_string.h"

void *my_memcpy(void *dest, const void *src, my_size_t n) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    my_size_t i = 0;
    while (i < n) {
        d[i] = s[i];
        i++;
    }
    return dest;
}