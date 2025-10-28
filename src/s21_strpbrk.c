#include "s21_string.h"

char* s21_strpbrk(const char* str1, const char* str2) {
  while (*str1 != '\0') {
    const char* s = str2;
    while (*s != '\0') {
      if (*str1 == *s) {
        return (char*)str1;  // use flag
      }
      s++;
    }
    str1++;
  }
  return NULL;  // use flag && replace with custom s21_NULL
}
