#include <stdlib.h>

#include "s21_string.h"

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  void *result = s21_NULL;

  if (src != s21_NULL && str != s21_NULL) {
    s21_size_t src_len = s21_strlen(src);
    s21_size_t str_len = s21_strlen(str);

    if (start_index <= src_len) {
      char *new_str = (char *)malloc((src_len + str_len + 1) * sizeof(char));

      if (new_str != s21_NULL) {
        s21_size_t i = 0;

        for (s21_size_t j = 0; j < start_index; j++, i++) new_str[i] = src[j];

        for (s21_size_t j = 0; j < str_len; j++, i++) new_str[i] = str[j];

        for (s21_size_t j = start_index; j <= src_len; j++, i++)
          new_str[i] = src[j];

        result = new_str;
      }
    }
  }

  return result;
}
