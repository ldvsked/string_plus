#include <stdlib.h>

#include "s21_string.h"

void *s21_to_lower(const char *str) {
  void *result = s21_NULL;

  if (str != s21_NULL) {
    s21_size_t len = s21_strlen(str);
    char *lower = (char *)malloc((len + 1) * sizeof(char));

    if (lower != s21_NULL) {
      for (s21_size_t i = 0; i <= len; i++) {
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
