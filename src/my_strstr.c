#include "my_string.h"

char *my_strstr(const char *haystack, const char *needle) {
    char *result = MY_NULL;

    if (!haystack || !needle) return result;

    if (*needle == '\0') {
        result = (char *)haystack;
    } else {
        while (*haystack != '\0' && result == MY_NULL) {
            const char *h = haystack;
            const char *n = needle;
            while (*h != '\0' && *n != '\0' && *h == *n) {
                h++;
                n++;
            }
            if (*n == '\0') {
                result = (char *)haystack;
            } else {
                haystack++;
            }
        }
    }

    return result;
}