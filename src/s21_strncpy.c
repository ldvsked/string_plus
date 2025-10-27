#include "s21_string.h"

char* s21_strncpy(char* dest, const char* src, s21_size_t n) {
  s21_size_t i = 0;
  while (src[i] != '\0' && i < n) {
    dest[i] = src[i];
    i++;
  }
  while (i < n) {  // <= это костыль? если < то надо вручную вне функции в
                   // тестах дописывать '\0
    dest[i] = '\0';
    i++;
  }
  return dest;
}
