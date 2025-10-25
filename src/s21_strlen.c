#include "s21_string.h"

size_t s21_strlen(const char *str) {
    size_t str_len = 0;
    while (*str++) {
        str_len++;
    }
    return str_len;
}
