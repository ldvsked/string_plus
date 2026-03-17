#include <stdlib.h>

#include "my_string.h"

void *my_insert(const char *src, const char *str, my_size_t start_index) {
    void *result = NULL;

    if (src != MY_NULL && str != MY_NULL) {
        my_size_t src_len = my_strlen(src);
        my_size_t str_len = my_strlen(str);

        if (start_index <= src_len) {
            char *new_str = (char *)malloc((src_len + str_len + 1) * sizeof(char));

            if (new_str != MY_NULL) {
                my_size_t i = 0;

                for (my_size_t j = 0; j < start_index; j++, i++)
                    new_str[i] = src[j];

                for (my_size_t j = 0; j < str_len; j++, i++)
                    new_str[i] = str[j];

                for (my_size_t j = start_index; j <= src_len; j++, i++)
                    new_str[i] = src[j];

                result = new_str;
            }
        }
    }

    return result;
}