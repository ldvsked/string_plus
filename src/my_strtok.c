#include "my_string.h"

static int is_delimiter(char c, const char *delim) {
    const char *d = delim;
    int found = 0;
    while (*d != '\0' && !found) {
        if (c == *d) {
            found = 1;
        }
        d++;
    }
    return found;
}

static char *skip_delimiters(char *str, const char *delim) {
    while (str && *str != '\0') {
        if (!is_delimiter(*str, delim)) {
            break;
        }
        str++;
    }
    return str;
}

static char *find_token_end(char *str, const char *delim) {
    char *token = MY_NULL;
    while (str && *str != '\0' && token == MY_NULL) {
        if (is_delimiter(*str, delim)) {
            *str = '\0';
            token = str + 1;
        }
        str++;
    }
    return token;
}

char *my_strtok(char *str, const char *delim) {
    static char *saved = MY_NULL;
    char *token_start = MY_NULL;

    if (str != MY_NULL) {
        saved = str;
    }

    if (saved != MY_NULL) {
        saved = skip_delimiters(saved, delim);

        if (*saved != '\0') {
            token_start = saved;
            saved = find_token_end(saved, delim);
        } else {
            saved = MY_NULL;
        }
    }

    return token_start;
}