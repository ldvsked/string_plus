#include "s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t count = 0;
  int continue_search = 1;

  while (*str1 != '\0' && continue_search) {
    const char *s = str2;
    int found_in_str2 = 0;
    while (*s != '\0' && !found_in_str2) {
      if (*str1 == *s) {
        found_in_str2 = 1;
      }
      s++;
    }
    if (found_in_str2) {
      continue_search = 0;
    } else {
      count++;
      str1++;
    }
  }

  return count;
}
