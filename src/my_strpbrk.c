#include "my_string.h"

char *my_strpbrk(const char *str1, const char *str2) {
    char *result = MY_NULL;

    if (!str1 || !str2) return result;

    while (*str1 != '\0' && result == MY_NULL) {
        const char *s = str2;
        while (*s != '\0' && result == MY_NULL) {
            if (*str1 == *s) {
                result = (char *)str1;
            }
            s++;
        }
        if (result == MY_NULL) {
            str1++;
        }
    }

    return result;
}