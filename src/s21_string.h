#ifndef s21_string_h
#define s21_string_h

#include <stdio.h>

typedef unsigned long s21_size_t;

// void *memchr(const void *str, int c, size_t n);
// int memcmp(const void *str1, const void *str2, size_t n);
// void *memcpy(void *dest, const void *src, size_t n);
// void *memset(void *str, int c, size_t n);
char* s21_strncat(char* dest, const char* src, s21_size_t n);
char* s21_strchr(const char* str, int c);
int s21_strncmp(const char* str1, const char* str2, s21_size_t n);
char* s21_strncpy(char* dest, const char* src, s21_size_t n);
// s21_size_t strcspn(const char *str1, const char *str2);
// char *strerror(int errnum);
s21_size_t s21_strlen(const char* str);
char* s21_strpbrk(const char* str1, const char* str2);
// char *strrchr(const char *str, int c);
// char *strstr(const char *haystack, const char *needle);
// char *strtok(char *str, const char *delim);

#endif  // s21_string_h
