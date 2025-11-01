#include "s21_string.h"

char *s21_strrchr(const char *str, int c) {
  char *result = NULL;

  while (*str != '\0') {
    if (*str == c) {
      result = (char *)str;
    }
    str++;
  }

  if (c == '\0') {
    result = (char *)str;
  }

  return result;
}
