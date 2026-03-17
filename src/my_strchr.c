#include "my_string.h"

char *my_strchr(const char *str, int c) {
    char *result = MY_NULL;

    while (*str != '\0' && result == MY_NULL) {
        if (*str == c) {
            result = (char *)str;
        } else {
            str++;
        }
    }

    if (result == MY_NULL && c == '\0') {
        result = (char *)str;
    }

    return result;
}