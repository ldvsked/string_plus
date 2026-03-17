#include "my_string.h"

char *my_strncat(char *dest, const char *src, my_size_t n) {
    if (!dest || !src) return dest;

    char *d = dest;
    while (*d != '\0') {
        d++;
    }

    while (n-- && *src != '\0') {
        *d++ = *src++;
    }

    *d = '\0';
    return dest;
}