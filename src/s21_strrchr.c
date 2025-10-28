#include "s21_string.h"

char* s21_strrchr(const char* str, int c) {
  const char* last = NULL;  // replace with custom s21_NULL
  while (*str != '\0') {
    if (*str == c) {
      last = str;
    }
    str++;
  }
  if (c == '\0') {
    return (char*)str;  // use flag
  }

  return (char*)last;  // use flag
}
