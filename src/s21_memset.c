#include "s21_string.h"

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *s = (unsigned char *)str;
  unsigned char uc = (unsigned char)c;
  s21_size_t i = 0;

  while (i < n) {
    s[i] = uc;
    i++;
  }

  return str;
}
