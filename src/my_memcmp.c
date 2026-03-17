#include "my_string.h"

int my_memcmp(const void *str1, const void *str2, my_size_t n) {
    const unsigned char *s1 = (const unsigned char *)str1;
    const unsigned char *s2 = (const unsigned char *)str2;
    my_size_t i = 0;
    int result = 0;
    int done = 0;

    while (i < n && !done) {
        if (s1[i] != s2[i]) {
            result = (int)s1[i] - (int)s2[i];
            done = 1;
        } else {
            i++;
        }
    }
    return result;
}