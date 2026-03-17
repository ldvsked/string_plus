#include "my_string.h"

my_size_t my_strlen(const char *str) {
    my_size_t str_len = 0;
    while (str && *str++) {
        str_len++;
    }
    return str_len;
}