#include <stdlib.h>

#include "s21_string.h"

void *s21_trim(const char *src, const char *trim_chars) {
  void *result = s21_NULL;

  if (src != s21_NULL) {
    const char *chars = trim_chars;

    if (chars == s21_NULL || *chars == '\0') {
      chars = " \t\n\r\f\v";
    }

    s21_size_t src_len = s21_strlen(src);
    s21_size_t start = 0;

    while (start < src_len && s21_strchr(chars, src[start]) != s21_NULL) {
      start++;
    }

    char *trimmed = (char *)malloc(1);

    if (trimmed != s21_NULL && start < src_len) {
      s21_size_t end = src_len - 1;

      while (end > start && s21_strchr(chars, src[end]) != s21_NULL) {
        end--;
      }

      s21_size_t result_len = end - start + 1;
      char *temp = (char *)realloc(trimmed, (result_len + 1) * sizeof(char));

      if (temp != s21_NULL) {
        trimmed = temp;
        for (s21_size_t i = 0; i < result_len; i++) trimmed[i] = src[start + i];

        trimmed[result_len] = '\0';
        result = trimmed;
      }
    } else if (trimmed != s21_NULL) {
      trimmed[0] = '\0';
      result = trimmed;
    }
  }

  return result;
}
