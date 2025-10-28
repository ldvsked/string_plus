#include "s21_string.h"

char* s21_strchr(const char* str, int c) {
  while (*str != '\0') {
    if (*str == c) {
      return (char*)str;  // use flag
    }
    str++;
  }
  if (c == '\0') {
    return (char*)str;  // use flag
  }
  return NULL;  // use flag && replace with custom s21_NULL
}
