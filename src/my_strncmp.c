#include "my_string.h"

int my_strncmp(const char *str1, const char *str2, my_size_t n) {
    my_size_t length = 0;
    int result = 0;

    while ((*(str1 + length) != '\0' || *(str2 + length) != '\0') &&
           result == 0 && length < n) {
        if (*(str1 + length) > *(str2 + length)) {
            result = 1;
        } else if (*(str1 + length) < *(str2 + length)) {
            result = -1;
        }
        length++;
    }

    return result;
}