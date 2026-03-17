#include <stdlib.h>
#include "my_string.h"

void *my_trim(const char *src, const char *trim_chars) {
    void *result = MY_NULL;

    if (src != MY_NULL) {
        const char *chars = trim_chars;

        if (chars == MY_NULL || *chars == '\0') {
            chars = " \t\n\r\f\v";
        }

        my_size_t src_len = my_strlen(src);
        my_size_t start = 0;

        while (start < src_len && my_strchr(chars, src[start]) != MY_NULL) {
            start++;
        }

        char *trimmed = (char *)malloc(1);

        if (trimmed != MY_NULL && start < src_len) {
            my_size_t end = src_len - 1;

            while (end > start && my_strchr(chars, src[end]) != MY_NULL) {
                end--;
            }

            my_size_t result_len = end - start + 1;
            char *temp = (char *)realloc(trimmed, (result_len + 1) * sizeof(char));

            if (temp != MY_NULL) {
                trimmed = temp;
                for (my_size_t i = 0; i < result_len; i++) trimmed[i] = src[start + i];

                trimmed[result_len] = '\0';
                result = trimmed;
            }
        } else if (trimmed != MY_NULL) {
            trimmed[0] = '\0';
            result = trimmed;
        }
    }

    return result;
}