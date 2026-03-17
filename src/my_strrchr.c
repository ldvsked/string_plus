#include "my_string.h"

char *my_strrchr(const char *str, int c) {
    char *result = MY_NULL;

    if (!str) return result;

    while (*str != '\0') {
        if (*str == c) {
            result = (char *)str;
        }
        str++;
    }

    if (c == '\0') {
        result = (char *)str;
    }

    return result;
}