#include <string.h>

#include "s21_string.h"

char* s21_strchr(const char* str, int c) {
  while (*str != '\0') {
    if (*str == c) {
      return (char*)str;
    }
    str++;
  }
  if (c == '\0') {
    return (char*)str;
  }
  return NULL;
}

int main() {
  const char* str = "Hello, world!";
  char* s21_pos;
  s21_pos = s21_strchr(str, 'o');
  char* native_pos;
  native_pos = strchr(str, 'o');
  puts(s21_pos);
  puts(native_pos);

  return 0;
}
