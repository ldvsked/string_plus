#include "s21_string.h"

char *s21_strchr(const char *str, int c) {
  char *result = NULL;

  while (*str != '\0' && result == NULL) {
    if (*str == c) {
      result = (char *)str;
    } else {
      str++;
    }
  }

  if (result == NULL && c == '\0') {
    result = (char *)str;
  }

  return result;
}
