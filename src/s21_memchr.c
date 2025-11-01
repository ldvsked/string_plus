#include "s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *s = (const unsigned char *)str;
  unsigned char uc = (unsigned char)c;
  void *result = s21_NULL;
  int found = 0;
  s21_size_t i = 0;

  while (i < n && !found) {
    if (s[i] == uc) {
      result = (void *)(s + i);
      found = 1;
    } else {
      i++;
    }
  }

  return result;
}
