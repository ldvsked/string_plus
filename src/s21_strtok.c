#include "s21_string.h"

static int is_delimiter(char c, const char* delim) {
  const char* d = delim;
  int finded = 0;
  while (*d != '\0' && !finded) {
    if (c == *d) {
      finded = 1;
    }
    d++;
  }
  return finded;
}

static char* skip_delimiters(char* str, const char* delim) {
  while (*str != '\0') {
    if (!is_delimiter(*str, delim)) {
      break;
    }
    str++;
  }
  return str;
}

static char* find_token_end(char* str, const char* delim) {
  static char* finded = s21_NULL;
  while (*str != '\0') {
    if (is_delimiter(*str, delim) && finded == s21_NULL) {
      *str = '\0';
      finded = str + 1;
    }
    str++;
  }
  return finded;
}

char* s21_strtok(char* str, const char* delim) {
  static char* saved = s21_NULL;
  char* token_start = s21_NULL;
  
  if (str != s21_NULL) {
    saved = str;
  }
  
  if (saved != s21_NULL) {
    saved = skip_delimiters(saved, delim);
    
    if (*saved != '\0') {
      token_start = saved;
      saved = find_token_end(saved, delim);
    } else {
      saved = s21_NULL;
    }
  }
  
  return token_start;
}
