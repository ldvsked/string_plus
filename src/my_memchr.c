#include "my_string.h"

void *my_memchr(const void *str, int c, my_size_t n) {
    const unsigned char *s = (const unsigned char *)str;
    unsigned char uc = (unsigned char)c;
    void *result = MY_NULL;
    int found = 0;
    my_size_t i = 0;

    while (i < n && !found) {
        if (s[i] == uc) {
            result = (void *)(s + i);
            found = 1;
        } else {
            i++;
        }
    }

    return result;
}