#include "s21_string.h"

char *s21_strpbrk(const char *str1, const char *str2) {
  char *result = NULL;

  while (*str1 != '\0' && result == NULL) {
    const char *s = str2;
    while (*s != '\0' && result == NULL) {
      if (*str1 == *s) {
        result = (char *)str1;
      }
      s++;
    }
    if (result == NULL) {
      str1++;
    }
  }

  return result;
}
