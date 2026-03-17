#include "my_string.h"

my_size_t my_strcspn(const char *str1, const char *str2) {
    my_size_t count = 0;
    int continue_search = 1;

    while (*str1 != '\0' && continue_search) {
        const char *s = str2;
        int found_in_str2 = 0;
        while (*s != '\0' && !found_in_str2) {
            if (*str1 == *s) {
                found_in_str2 = 1;
            }
            s++;
        }
        if (found_in_str2) {
            continue_search = 0;
        } else {
            count++;
            str1++;
        }
    }

    return count;
}