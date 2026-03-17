#include <stdlib.h>
#include "my_string.h"

void *my_to_upper(const char *str) {
    void *result = MY_NULL;

    if (str != MY_NULL) {
        my_size_t len = my_strlen(str);
        char *upper = (char *)malloc((len + 1) * sizeof(char));

        if (upper != MY_NULL) {
            for (my_size_t i = 0; i <= len; i++) {
                if (str[i] >= 'a' && str[i] <= 'z')
                    upper[i] = str[i] - ('a' - 'A');
                else
                    upper[i] = str[i];
            }
            result = upper;
        }
    }

    return result;
}