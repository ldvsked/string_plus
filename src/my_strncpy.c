#include "my_string.h"

char *my_strncpy(char *dest, const char *src, my_size_t n) {
    my_size_t i = 0;

    while (src && src[i] != '\0' && i < n) {
        dest[i] = src[i];
        i++;
    }

    while (i < n) {
        dest[i] = '\0';
        i++;
    }

    return dest;
}