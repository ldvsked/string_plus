#include <stdlib.h>

#include "s21_string.h"

void *s21_to_upper(const char *str) {
  void *result = s21_NULL;

  if (str != s21_NULL) {
    s21_size_t len = s21_strlen(str);
    char *upper = (char *)malloc((len + 1) * sizeof(char));

    if (upper != s21_NULL) {
      for (s21_size_t i = 0; i <= len; i++) {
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
