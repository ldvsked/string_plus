#include <stdlib.h>
#include "my_string.h"

void *my_to_lower(const char *str) {
    void *result = MY_NULL;

    if (str != MY_NULL) {
        my_size_t len = my_strlen(str);
        char *lower = (char *)malloc((len + 1) * sizeof(char));

        if (lower != MY_NULL) {
            for (my_size_t i = 0; i <= len; i++) {
                if (str[i] >= 'A' && str[i] <= 'Z')
                    lower[i] = str[i] + ('a' - 'A');
                else
                    lower[i] = str[i];
            }
            result = lower;
        }
    }

    return result;
}