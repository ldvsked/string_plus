#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/s21_string.h"

START_TEST(test_s21_strlen) {
  ck_assert(s21_strlen("Hello World") == strlen("Hello World"));
  ck_assert(s21_strlen("123") == strlen("123"));
  ck_assert(s21_strlen("") == strlen(""));
  ck_assert(s21_strlen(" ") == strlen(" "));

  ck_assert(s21_strlen("Hello world\0") == strlen("Hello world\0"));
  ck_assert(s21_strlen("Hello world\n\0") == strlen("Hello world\n\0"));
  ck_assert(s21_strlen("a\n\0") == strlen("a\n\0"));
  ck_assert(s21_strlen(" \n\0") == strlen(" \n\0"));
  ck_assert(s21_strlen(" \0") == strlen(" \0"));
  ck_assert(s21_strlen("\n\0") == strlen("\n\0"));
  ck_assert(s21_strlen("\0") == strlen("\0"));
}
END_TEST

START_TEST(test_s21_strncpy) {
  char data1[] = "Hello";
  //   char data2[] = "";
  //   char data3[] = "a\n\0";
  //   char data4[] = " \n\0";
  //   char data5[] = " \0";
  //   char data6[] = "\n\0";
  //   char data7[] = "\0";

  // n < dst - все помещается, копируем всю строку и дополняем нулями остаток
  char s21_dest1[20];
  char native_dest1[20];
  s21_strncpy(s21_dest1, data1, strlen(data1));
  strncpy(native_dest1, data1, strlen(data1));
  s21_dest1[strlen(data1)] = '\0';
  native_dest1[strlen(data1)] = '\0';
  // ck_assert(strcmp(s21_dest1, native_dest1) == 0);
  ck_assert_str_eq(s21_dest1, native_dest1);

  // n == dst помещается
  char s21_dest2[strlen(data1)];
  char native_dest2[strlen(data1)];
  s21_strncpy(s21_dest2, data1, strlen(data1));
  strncpy(native_dest2, data1, strlen(data1));
  s21_dest2[strlen(data1)] = '\0';
  native_dest2[strlen(data1)] = '\0';
  // ck_assert(strcmp(s21_dest2, native_dest2) == 0);
  ck_assert_str_eq(s21_dest2, native_dest2);

  char s21_dest3[20];
  char native_dest3[20];
  s21_strncpy(s21_dest3, data1, strlen(data1));
  strncpy(native_dest3, data1, strlen(data1));
  s21_dest3[strlen(data1)] = '\0';
  native_dest3[strlen(data1)] = '\0';
  // ck_assert(strcmp(s21_dest3, native_dest3) == 0);
  ck_assert_str_eq(s21_dest3, native_dest3);

  // n < dst - все помещается. пытаемся скопировать больше длины строки
  char s21_dest4[20];
  char native_dest4[20];
  s21_strncpy(s21_dest4, data1, 10);
  strncpy(native_dest4, data1, 10);
  s21_dest4[strlen(data1)] = '\0';
  native_dest4[strlen(data1)] = '\0';
  // ck_assert(strcmp(s21_dest4, native_dest4) == 0);
  ck_assert_str_eq(s21_dest4, native_dest4);
}
END_TEST

START_TEST(test_s21_strncmp) {
  ck_assert(s21_strncmp("Hello", "Hello", 5) == strncmp("Hello", "Hello", 5));
  ck_assert_int_eq(s21_strncmp("Hel", "Hello", 5) > 0,
                   strncmp("Hel", "Hello", 5) > 0);
  ck_assert_int_eq(s21_strncmp("abx", "bfls", 6) > 0,
                   strncmp("abx", "bfls", 6) > 0);
  ck_assert_int_eq(s21_strncmp("mama", "mbma", 1) > 0,
                   strncmp("mama", "mbma", 1) > 0);
  ck_assert_int_eq(s21_strncmp("mama", "mbma", 4) > 0,
                   strncmp("mama", "mbma", 4) > 0);
  ck_assert(
      s21_strncmp("Hello world\n\0", "Hello world\n\0",
                  strlen("Hello world\n\0")) ==
      strncmp("Hello world\n\0", "Hello world\n\0", strlen("Hello world\n\0")));
}

START_TEST(test_s21_strncat) {
  // добавится только два символа
  char s21_buffer1[32] = "Test";
  char native_buffer1[32] = "Test";
  s21_strncat(s21_buffer1, "123456", 2);
  strncat(native_buffer1, "123456", 2);
  // ck_assert(strcmp(s21_buffer1, native_buffer1) == 0);
  ck_assert_str_eq(s21_buffer1, native_buffer1);

  // все поместится
  char s21_buffer2[32] = "Test";
  char native_buffer2[32] = "Test";
  s21_strncat(s21_buffer2, "123456", 10);
  strncat(native_buffer2, "123456", 10);
  // ck_assert(strcmp(s21_buffer2, native_buffer2) == 0);
  ck_assert_str_eq(s21_buffer2, native_buffer2);
}

START_TEST(test_strchr_found_first) {
  const char *str = "Hello, world!";

  char *result1 = s21_strchr(str, 'H');
  char *result2 = strchr(str, 'H');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_found_middle) {
  const char *str = "Hello, world!";

  char *result1 = s21_strchr(str, 'o');
  char *result2 = strchr(str, 'o');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_found_last) {
  const char *str = "Hello, world!";

  char *result1 = s21_strchr(str, '!');
  char *result2 = strchr(str, '!');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_not_found) {
  const char *str = "Hello, world!";

  char *result1 = s21_strchr(str, 'z');
  char *result2 = strchr(str, 'z');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_null(result1);
}
END_TEST

START_TEST(test_strchr_null_terminator) {
  const char *str = "Hello";

  char *result1 = s21_strchr(str, '\0');
  char *result2 = strchr(str, '\0');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_nonnull(result1);
}
END_TEST

START_TEST(test_strchr_empty_string) {
  const char *str = "";

  char *result1 = s21_strchr(str, 'a');
  char *result2 = strchr(str, 'a');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_null(result1);
}
END_TEST

START_TEST(test_s21_strpbrk) {
  const char *str1 = "Hello, world!";
  const char *str2 = "abcde";
  char *s21_result;
  char *native_result;

  s21_result = s21_strpbrk(str1, str2);
  native_result = strpbrk(str1, str2);
  ck_assert_ptr_eq(s21_result, native_result);

  const char *str3 = "12345";
  const char *str4 = "xyz";
  s21_result = s21_strpbrk(str3, str4);
  native_result = strpbrk(str3, str4);
  ck_assert_ptr_eq(s21_result, native_result);
}

START_TEST(test_s21_strrchr) {
  const char *str = "Hello, world!";
  char *s21_result;
  char *native_result;

  s21_result = s21_strrchr(str, 'o');
  native_result = strrchr(str, 'o');
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strrchr(str, 'H');
  native_result = strrchr(str, 'H');
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strrchr(str, 'z');
  native_result = strrchr(str, 'z');
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strrchr(str, '\0');
  native_result = strrchr(str, '\0');
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strrchr(str, 'l');
  native_result = strrchr(str, 'l');
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strrchr(str, 'e');
  native_result = strrchr(str, 'e');
  ck_assert_ptr_eq(s21_result, native_result);
}

START_TEST(test_s21_strstr) {
  const char *haystack = "Hello, world!";
  const char *needle1 = "world";
  const char *needle2 = "lo";
  const char *needle3 = "xyz";
  const char *needle4 = "";
  char *s21_result;
  char *native_result;

  s21_result = s21_strstr(haystack, needle1);
  native_result = strstr(haystack, needle1);
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strstr(haystack, needle2);
  native_result = strstr(haystack, needle2);
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strstr(haystack, needle3);
  native_result = strstr(haystack, needle3);
  ck_assert_ptr_eq(s21_result, native_result);

  s21_result = s21_strstr(haystack, needle4);
  native_result = strstr(haystack, needle4);
  ck_assert_ptr_eq(s21_result, native_result);
}

START_TEST(test_strtok_basic) {
  char str1[] = "Hello,world!test";
  char str2[] = "Hello,world!test";

  char *token1 = s21_strtok(str1, ",!");
  char *token2 = strtok(str2, ",!");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, ",!");
  token2 = strtok(NULL, ",!");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, ",!");
  token2 = strtok(NULL, ",!");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, ",!");
  token2 = strtok(NULL, ",!");
  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_strtok_multiple_delimiters) {
  char str1[] = "  apple  banana  cherry  ";
  char str2[] = "  apple  banana  cherry  ";

  char *token1 = s21_strtok(str1, " ");
  char *token2 = strtok(str2, " ");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, " ");
  token2 = strtok(NULL, " ");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, " ");
  token2 = strtok(NULL, " ");
  ck_assert_str_eq(token1, token2);

  token1 = s21_strtok(s21_NULL, " ");
  token2 = strtok(NULL, " ");
  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_strtok_various_delimiters) {
  char str1[] = "one:two;three,four.five";
  char str2[] = "one:two;three,four.five";

  char *token1 = s21_strtok(str1, ":;,.");
  char *token2 = strtok(str2, ":;,.");

  while (token1 != NULL && token2 != NULL) {
    ck_assert_str_eq(token1, token2);
    token1 = s21_strtok(s21_NULL, ":;,.");
    token2 = strtok(NULL, ":;,.");
  }

  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_strtok_empty_string) {
  char str1[] = "";
  char str2[] = "";

  char *token1 = s21_strtok(str1, ",");
  char *token2 = strtok(str2, ",");

  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_strtok_only_delimiters) {
  char str1[] = ",,,;;;";
  char str2[] = ",,,;;;";

  char *token1 = s21_strtok(str1, ",;");
  char *token2 = strtok(str2, ",;");

  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_strcspn_basic) {
  const char *str1 = "12345abc";
  const char *str2 = "abcdefg";

  size_t result1 = s21_strcspn(str1, str2);
  size_t result2 = strcspn(str1, str2);

  ck_assert_uint_eq(result1, result2);
}
END_TEST

START_TEST(test_strcspn_first_char) {
  const char *str1 = "Hello";
  const char *str2 = "H";

  size_t result1 = s21_strcspn(str1, str2);
  size_t result2 = strcspn(str1, str2);

  ck_assert_uint_eq(result1, result2);
}
END_TEST

START_TEST(test_strcspn_no_match) {
  const char *str1 = "12345";
  const char *str2 = "abc";

  size_t result1 = s21_strcspn(str1, str2);
  size_t result2 = strcspn(str1, str2);

  ck_assert_uint_eq(result1, result2);
}
END_TEST

START_TEST(test_strcspn_empty_str2) {
  const char *str1 = "Hello";
  const char *str2 = "";

  size_t result1 = s21_strcspn(str1, str2);
  size_t result2 = strcspn(str1, str2);

  ck_assert_uint_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_found) {
  const char str[] = "Hello, world!";

  void *result1 = s21_memchr(str, 'o', 13);
  void *result2 = memchr(str, 'o', 13);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_not_found) {
  const char str[] = "Hello, world!";

  void *result1 = s21_memchr(str, 'z', 13);
  void *result2 = memchr(str, 'z', 13);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_limited_search) {
  const char str[] = "Hello, world!";

  void *result1 = s21_memchr(str, 'o', 3);
  void *result2 = memchr(str, 'o', 3);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_null_byte) {
  const char str[] = "Hello\0world";

  void *result1 = s21_memchr(str, '\0', 11);
  void *result2 = memchr(str, '\0', 11);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_first_byte) {
  const char str[] = "Hello";

  void *result1 = s21_memchr(str, 'H', 5);
  void *result2 = memchr(str, 'H', 5);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_last_byte) {
  const char str[] = "Hello";

  void *result1 = s21_memchr(str, 'o', 5);
  void *result2 = memchr(str, 'o', 5);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_zero_length) {
  const char str[] = "Hello";

  void *result1 = s21_memchr(str, 'H', 0);
  void *result2 = memchr(str, 'H', 0);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memchr_binary_data) {
  const unsigned char data[] = {0x01, 0x02, 0x03, 0x04, 0x05};

  void *result1 = s21_memchr(data, 0x03, 5);
  void *result2 = memchr(data, 0x03, 5);

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_memcmp_equal) {
  const char str1[] = "Hello";
  const char str2[] = "Hello";

  int result1 = s21_memcmp(str1, str2, 5);
  int result2 = memcmp(str1, str2, 5);

  ck_assert_int_eq(result1, result2);
}
END_TEST

START_TEST(test_memcmp_less) {
  const char str1[] = "Hello";
  const char str2[] = "Hxllo";

  int result1 = s21_memcmp(str1, str2, 5);
  int result2 = memcmp(str1, str2, 5);

  ck_assert_int_lt(result1, 0);
  ck_assert_int_lt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_greater) {
  const char str1[] = "Hxllo";
  const char str2[] = "Hello";

  int result1 = s21_memcmp(str1, str2, 5);
  int result2 = memcmp(str1, str2, 5);

  ck_assert_int_gt(result1, 0);
  ck_assert_int_gt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_partial_equal) {
  const char str1[] = "abcde";
  const char str2[] = "abcdf";

  int result1 = s21_memcmp(str1, str2, 3);
  int result2 = memcmp(str1, str2, 3);

  ck_assert_int_eq(result1, result2);
}
END_TEST

START_TEST(test_memcmp_zero_length) {
  const char str1[] = "Hello";
  const char str2[] = "World";

  int result1 = s21_memcmp(str1, str2, 0);
  int result2 = memcmp(str1, str2, 0);

  ck_assert_int_eq(result1, result2);
  ck_assert_int_eq(result1, 0);
}
END_TEST

START_TEST(test_memcmp_with_null_bytes) {
  const char str1[] = "Hello\0World";
  const char str2[] = "Hello\0Test";

  int result1 = s21_memcmp(str1, str2, 11);
  int result2 = memcmp(str1, str2, 11);

  ck_assert_int_gt(result1, 0);
  ck_assert_int_gt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_unsigned_bytes) {
  const unsigned char str1[] = {0x01, 0x02, 0xFF, 0x04};
  const unsigned char str2[] = {0x01, 0x02, 0x03, 0x04};

  int result1 = s21_memcmp(str1, str2, 4);
  int result2 = memcmp(str1, str2, 4);

  ck_assert_int_gt(result1, 0);
  ck_assert_int_gt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_binary_data) {
  const unsigned char data1[] = {0x00, 0x01, 0x02, 0x03, 0x04};
  const unsigned char data2[] = {0x00, 0x01, 0x02, 0x03, 0x04};

  int result1 = s21_memcmp(data1, data2, 5);
  int result2 = memcmp(data1, data2, 5);

  ck_assert_int_eq(result1, result2);
  ck_assert_int_eq(result1, 0);
}
END_TEST

START_TEST(test_memcmp_first_byte_different) {
  const char str1[] = "abc";
  const char str2[] = "Abc";

  int result1 = s21_memcmp(str1, str2, 3);
  int result2 = memcmp(str1, str2, 3);

  ck_assert_int_gt(result1, 0);
  ck_assert_int_gt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_last_byte_different) {
  const char str1[] = "abcd";
  const char str2[] = "abce";

  int result1 = s21_memcmp(str1, str2, 4);
  int result2 = memcmp(str1, str2, 4);

  ck_assert_int_lt(result1, 0);
  ck_assert_int_lt(result2, 0);
}
END_TEST

START_TEST(test_memcmp_identical_strings) {
  const char str[] = "Test string for comparison";

  int result1 = s21_memcmp(str, str, 26);
  int result2 = memcmp(str, str, 26);

  ck_assert_int_eq(result1, result2);
  ck_assert_int_eq(result1, 0);
}
END_TEST

START_TEST(test_memcpy_string) {
  char src[] = "Hello, world!";
  char dest1[20] = {0};
  char dest2[20] = {0};

  s21_memcpy(dest1, src, 14);
  memcpy(dest2, src, 14);

  ck_assert_mem_eq(dest1, dest2, 14);
}
END_TEST

START_TEST(test_memcpy_integers) {
  int src[] = {1, 2, 3, 4, 5};
  int dest1[5] = {0};
  int dest2[5] = {0};

  s21_memcpy(dest1, src, sizeof(src));
  memcpy(dest2, src, sizeof(src));

  ck_assert_mem_eq(dest1, dest2, sizeof(src));
}
END_TEST

START_TEST(test_memcpy_partial) {
  char src[] = "abcdefgh";
  char dest1[10] = {0};
  char dest2[10] = {0};

  s21_memcpy(dest1, src, 4);
  memcpy(dest2, src, 4);

  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_memcpy_zero_length) {
  char src[] = "Hello";
  char dest1[10] = "World";
  char dest2[10] = "World";

  void *ret1 = s21_memcpy(dest1, src, 0);
  void *ret2 = memcpy(dest2, src, 0);

  ck_assert_ptr_eq(ret1, dest1);
  ck_assert_ptr_eq(ret2, dest2);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_memcpy_with_null_bytes) {
  char src[] = "Hello\0World";
  char dest1[15] = {0};
  char dest2[15] = {0};

  s21_memcpy(dest1, src, 11);
  memcpy(dest2, src, 11);

  ck_assert_mem_eq(dest1, dest2, 11);
}
END_TEST

START_TEST(test_memcpy_binary_data) {
  unsigned char src[] = {0x00, 0x01, 0xFF, 0xAB, 0xCD};
  unsigned char dest1[5] = {0};
  unsigned char dest2[5] = {0};

  s21_memcpy(dest1, src, 5);
  memcpy(dest2, src, 5);

  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(test_memcpy_return_value) {
  char src[] = "Test";
  char dest[10];

  void *ret1 = s21_memcpy(dest, src, 5);
  void *ret2 = memcpy(dest, src, 5);

  ck_assert_ptr_eq(ret1, dest);
  ck_assert_ptr_eq(ret2, dest);
}
END_TEST

START_TEST(test_memcpy_large_data) {
  char src[1000];
  char dest1[1000] = {0};
  char dest2[1000] = {0};

  for (int i = 0; i < 1000; i++) {
    src[i] = (char)(i % 256);
  }

  s21_memcpy(dest1, src, 1000);
  memcpy(dest2, src, 1000);

  ck_assert_mem_eq(dest1, dest2, 1000);
}
END_TEST

START_TEST(test_memcpy_struct) {
  struct TestStruct {
    int a;
    char b;
    double c;
  };

  struct TestStruct src = {42, 'X', 3.14};
  struct TestStruct dest1, dest2;

  s21_memcpy(&dest1, &src, sizeof(struct TestStruct));
  memcpy(&dest2, &src, sizeof(struct TestStruct));

  ck_assert_int_eq(dest1.a, dest2.a);
  ck_assert_int_eq(dest1.b, dest2.b);
  ck_assert_double_eq(dest1.c, dest2.c);
}
END_TEST

START_TEST(test_memcpy_single_byte) {
  char src = 'A';
  char dest1, dest2;

  s21_memcpy(&dest1, &src, 1);
  memcpy(&dest2, &src, 1);

  ck_assert_int_eq(dest1, dest2);
}
END_TEST

START_TEST(test_memcpy_aligned_data) {
  long src[] = {100L, 200L, 300L, 400L};
  long dest1[4] = {0};
  long dest2[4] = {0};

  s21_memcpy(dest1, src, sizeof(src));
  memcpy(dest2, src, sizeof(src));

  ck_assert_mem_eq(dest1, dest2, sizeof(src));
}
END_TEST

START_TEST(test_strerror_success) {
  char *result1 = s21_strerror(0);
  char *result2 = strerror(0);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_eperm) {
  char *result1 = s21_strerror(1);
  char *result2 = strerror(1);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_enoent) {
  char *result1 = s21_strerror(2);
  char *result2 = strerror(2);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_eintr) {
  char *result1 = s21_strerror(4);
  char *result2 = strerror(4);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_ebadf) {
  char *result1 = s21_strerror(9);
  char *result2 = strerror(9);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_enomem) {
  char *result1 = s21_strerror(12);
  char *result2 = strerror(12);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_eacces) {
  char *result1 = s21_strerror(13);
  char *result2 = strerror(13);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_einval) {
  char *result1 = s21_strerror(22);
  char *result2 = strerror(22);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_epipe) {
  char *result1 = s21_strerror(32);
  char *result2 = strerror(32);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_erange) {
  char *result1 = s21_strerror(34);
  char *result2 = strerror(34);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_last_valid) {
#if defined(__linux__)
  int last_errno = 133;
#elif defined(__APPLE__) || defined(__MACH__)
  int last_errno = 106;
#else
  int last_errno = 34;
#endif

  char *result1 = s21_strerror(last_errno);
  char *result2 = strerror(last_errno);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_negative) {
  char *result1 = s21_strerror(-1);
  char *result2 = strerror(-1);

  ck_assert_ptr_nonnull(result1);
  ck_assert_ptr_nonnull(result2);
}
END_TEST

START_TEST(test_strerror_large_positive) {
  char *result1 = s21_strerror(999);
  char *result2 = strerror(999);

  ck_assert_ptr_nonnull(result1);
  ck_assert_ptr_nonnull(result2);
}
END_TEST

START_TEST(test_strerror_beyond_max) {
  char *result1 = s21_strerror(200);

  ck_assert_ptr_nonnull(result1);
  ck_assert(strstr(result1, "Unknown") != NULL ||
            strstr(result1, "unknown") != NULL);
}
END_TEST

START_TEST(test_strerror_middle_range) {
  char *result1 = s21_strerror(50);
  char *result2 = strerror(50);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_eagain) {
  char *result1 = s21_strerror(11);
  char *result2 = strerror(11);
  ck_assert_str_eq(result1, result2);
}
END_TEST

START_TEST(test_strerror_multiple_calls) {
  char *r1 = s21_strerror(1);
  char *r2 = s21_strerror(2);
  char *r3 = s21_strerror(1);

  ck_assert_str_eq(r1, strerror(1));
  ck_assert_str_eq(r2, strerror(2));
  ck_assert_str_eq(r3, strerror(1));
}
END_TEST

START_TEST(test_strerror_all_common_errors) {
  for (int i = 0; i <= 34; i++) {
    char *result1 = s21_strerror(i);
    char *result2 = strerror(i);
    ck_assert_str_eq(result1, result2);
  }
}
END_TEST

START_TEST(test_memset_basic) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";

  void *result1 = s21_memset(str1, '*', 5);
  void *result2 = memset(str2, '*', 5);

  ck_assert_ptr_eq(result1, str1);
  ck_assert_ptr_eq(result2, str2);
  ck_assert_mem_eq(str1, str2, 20);
}
END_TEST

START_TEST(test_memset_zero_byte) {
  char str1[10] = "abcdefgh";
  char str2[10] = "abcdefgh";

  s21_memset(str1, '\0', 5);
  memset(str2, '\0', 5);

  ck_assert_mem_eq(str1, str2, 10);
}
END_TEST

START_TEST(test_memset_full_buffer) {
  char str1[10];
  char str2[10];

  s21_memset(str1, 'A', 10);
  memset(str2, 'A', 10);

  ck_assert_mem_eq(str1, str2, 10);
}
END_TEST

TCase *create_strlen_tcase(void) {
  TCase *tc = tcase_create("strlen");
  tcase_add_test(tc, test_s21_strlen);
  return tc;
}

TCase *create_strncpy_tcase(void) {
  TCase *tc = tcase_create("strncpy");
  tcase_add_test(tc, test_s21_strncpy);
  return tc;
}

TCase *create_strncmp_tcase(void) {
  TCase *tc = tcase_create("strncmp");
  tcase_add_test(tc, test_s21_strncmp);
  return tc;
}

TCase *create_strncat_tcase(void) {
  TCase *tc = tcase_create("strncat");
  tcase_add_test(tc, test_s21_strncat);
  return tc;
}

TCase *create_strchr_tcase(void) {
  TCase *tc = tcase_create("strchr");
  tcase_add_test(tc, test_strchr_found_first);
  tcase_add_test(tc, test_strchr_found_middle);
  tcase_add_test(tc, test_strchr_found_last);
  tcase_add_test(tc, test_strchr_not_found);
  tcase_add_test(tc, test_strchr_null_terminator);
  tcase_add_test(tc, test_strchr_empty_string);
  return tc;
}

TCase *create_strpbrk_tcase(void) {
  TCase *tc = tcase_create("strpbrk");
  tcase_add_test(tc, test_s21_strpbrk);
  return tc;
}

TCase *create_strrchr_tcase(void) {
  TCase *tc = tcase_create("strrchr");
  tcase_add_test(tc, test_s21_strrchr);
  return tc;
}

TCase *create_strstr_tcase(void) {
  TCase *tc = tcase_create("strstr");
  tcase_add_test(tc, test_s21_strstr);
  return tc;
}

TCase *create_strtok_tcase(void) {
  TCase *tc = tcase_create("strtok");
  tcase_add_test(tc, test_strtok_basic);
  tcase_add_test(tc, test_strtok_multiple_delimiters);
  tcase_add_test(tc, test_strtok_various_delimiters);
  tcase_add_test(tc, test_strtok_empty_string);
  tcase_add_test(tc, test_strtok_only_delimiters);
  return tc;
}

TCase *create_strcspn_tcase(void) {
  TCase *tc = tcase_create("strcspn");
  tcase_add_test(tc, test_strcspn_basic);
  tcase_add_test(tc, test_strcspn_first_char);
  tcase_add_test(tc, test_strcspn_no_match);
  tcase_add_test(tc, test_strcspn_empty_str2);
  return tc;
}

TCase *create_memchr_tcase(void) {
  TCase *tc = tcase_create("memchr");
  tcase_add_test(tc, test_memchr_found);
  tcase_add_test(tc, test_memchr_not_found);
  tcase_add_test(tc, test_memchr_limited_search);
  tcase_add_test(tc, test_memchr_null_byte);
  tcase_add_test(tc, test_memchr_first_byte);
  tcase_add_test(tc, test_memchr_last_byte);
  tcase_add_test(tc, test_memchr_zero_length);
  tcase_add_test(tc, test_memchr_binary_data);
  return tc;
}

TCase *create_memcmp_tcase(void) {
  TCase *tc = tcase_create("memcmp");
  tcase_add_test(tc, test_memcmp_equal);
  tcase_add_test(tc, test_memcmp_less);
  tcase_add_test(tc, test_memcmp_greater);
  tcase_add_test(tc, test_memcmp_partial_equal);
  tcase_add_test(tc, test_memcmp_zero_length);
  tcase_add_test(tc, test_memcmp_with_null_bytes);
  tcase_add_test(tc, test_memcmp_unsigned_bytes);
  tcase_add_test(tc, test_memcmp_binary_data);
  tcase_add_test(tc, test_memcmp_first_byte_different);
  tcase_add_test(tc, test_memcmp_last_byte_different);
  tcase_add_test(tc, test_memcmp_identical_strings);
  return tc;
}

TCase *create_memcpy_tcase(void) {
  TCase *tc = tcase_create("memcpy");
  tcase_add_test(tc, test_memcpy_string);
  tcase_add_test(tc, test_memcpy_integers);
  tcase_add_test(tc, test_memcpy_partial);
  tcase_add_test(tc, test_memcpy_zero_length);
  tcase_add_test(tc, test_memcpy_with_null_bytes);
  tcase_add_test(tc, test_memcpy_binary_data);
  tcase_add_test(tc, test_memcpy_return_value);
  tcase_add_test(tc, test_memcpy_large_data);
  tcase_add_test(tc, test_memcpy_struct);
  tcase_add_test(tc, test_memcpy_single_byte);
  tcase_add_test(tc, test_memcpy_aligned_data);
  return tc;
}

TCase *create_strerror_tcase(void) {
  TCase *tc = tcase_create("strerror");
  tcase_add_test(tc, test_strerror_success);
  tcase_add_test(tc, test_strerror_eperm);
  tcase_add_test(tc, test_strerror_enoent);
  tcase_add_test(tc, test_strerror_eintr);
  tcase_add_test(tc, test_strerror_ebadf);
  tcase_add_test(tc, test_strerror_enomem);
  tcase_add_test(tc, test_strerror_eacces);
  tcase_add_test(tc, test_strerror_einval);
  tcase_add_test(tc, test_strerror_epipe);
  tcase_add_test(tc, test_strerror_erange);
  tcase_add_test(tc, test_strerror_last_valid);
  tcase_add_test(tc, test_strerror_negative);
  tcase_add_test(tc, test_strerror_large_positive);
  tcase_add_test(tc, test_strerror_beyond_max);
  tcase_add_test(tc, test_strerror_middle_range);
  tcase_add_test(tc, test_strerror_eagain);
  tcase_add_test(tc, test_strerror_multiple_calls);
  tcase_add_test(tc, test_strerror_all_common_errors);
  return tc;
}

TCase *create_memset_tcase(void) {
  TCase *tc = tcase_create("memset");
  tcase_add_test(tc, test_memset_basic);
  tcase_add_test(tc, test_memset_zero_byte);
  tcase_add_test(tc, test_memset_full_buffer);
  return tc;
}

START_TEST(test_to_upper_basic) {
  char *result = (char *)s21_to_upper("hello");
  ck_assert_str_eq(result, "HELLO");
  free(result);
}
END_TEST

START_TEST(test_to_upper_mixed_case) {
  char *result = (char *)s21_to_upper("HeLLo WoRLd");
  ck_assert_str_eq(result, "HELLO WORLD");
  free(result);
}
END_TEST

START_TEST(test_to_upper_with_numbers) {
  char *result = (char *)s21_to_upper("hello123world");
  ck_assert_str_eq(result, "HELLO123WORLD");
  free(result);
}
END_TEST

START_TEST(test_to_upper_empty) {
  char *result = (char *)s21_to_upper("");
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_to_upper_null) {
  void *result = s21_to_upper(s21_NULL);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_to_upper_special_chars) {
  char *result = (char *)s21_to_upper("hello!@#$");
  ck_assert_str_eq(result, "HELLO!@#$");
  free(result);
}
END_TEST

START_TEST(test_insert_end) {
  char *result = (char *)s21_insert("Hello", " World", 5);
  ck_assert_str_eq(result, "Hello World");
  free(result);
}
END_TEST

START_TEST(test_insert_empty_src) {
  char *result = (char *)s21_insert("", "Hello", 0);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_insert_empty_str) {
  char *result = (char *)s21_insert("Hello", "", 2);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_insert_null_src) {
  void *result = s21_insert(s21_NULL, "test", 0);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_insert_null_str) {
  void *result = s21_insert("test", s21_NULL, 0);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_trim_spaces_left) {
  char *result = (char *)s21_trim("  Hello", s21_NULL);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_spaces_right) {
  char *result = (char *)s21_trim("Hello  ", s21_NULL);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_custom_chars) {
  char *result = (char *)s21_trim("***Hello***", "*");
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_multiple_custom_chars) {
  char *result = (char *)s21_trim("***Hello***", "*");
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_empty_after_trim) {
  char *result = (char *)s21_trim("     ", s21_NULL);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_trim_empty_string) {
  char *result = (char *)s21_trim("", s21_NULL);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_trim_null_src) {
  void *result = s21_trim(s21_NULL, s21_NULL);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_trim_no_trim_needed) {
  char *result = (char *)s21_trim("Hello", s21_NULL);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_tabs_and_newlines) {
  char *result = (char *)s21_trim("\t\nHello\t\n", s21_NULL);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_custom_empty_string) {
  char *result = (char *)s21_trim("abc", "");
  ck_assert_str_eq(result, "abc");
  free(result);
}
END_TEST

START_TEST(test_to_lower_basic) {
  char *result = (char *)s21_to_lower("HELLO");
  ck_assert_str_eq(result, "hello");
  free(result);
}
END_TEST

START_TEST(test_to_lower_empty) {
  char *result = (char *)s21_to_lower("");
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_to_lower_null) {
  void *result = s21_to_lower(s21_NULL);
  ck_assert_ptr_null(result);
}
END_TEST

TCase *create_to_upper_tcase(void) {
  TCase *tc = tcase_create("to_upper");
  tcase_add_test(tc, test_to_upper_basic);
  tcase_add_test(tc, test_to_upper_mixed_case);
  tcase_add_test(tc, test_to_upper_with_numbers);
  tcase_add_test(tc, test_to_upper_empty);
  tcase_add_test(tc, test_to_upper_null);
  tcase_add_test(tc, test_to_upper_special_chars);
  return tc;
}

TCase *create_to_lower_tcase(void) {
  TCase *tc = tcase_create("to_lower");
  tcase_add_test(tc, test_to_lower_basic);
  tcase_add_test(tc, test_to_lower_empty);
  tcase_add_test(tc, test_to_lower_null);
  return tc;
}

TCase *create_insert_tcase(void) {
  TCase *tc = tcase_create("insert");
  tcase_add_test(tc, test_insert_end);
  tcase_add_test(tc, test_insert_empty_src);
  tcase_add_test(tc, test_insert_empty_str);
  tcase_add_test(tc, test_insert_null_src);
  tcase_add_test(tc, test_insert_null_str);
  return tc;
}

TCase *create_trim_tcase(void) {
  TCase *tc = tcase_create("trim");
  tcase_add_test(tc, test_trim_spaces_left);
  tcase_add_test(tc, test_trim_spaces_right);
  tcase_add_test(tc, test_trim_custom_chars);
  tcase_add_test(tc, test_trim_multiple_custom_chars);
  tcase_add_test(tc, test_trim_empty_after_trim);
  tcase_add_test(tc, test_trim_empty_string);
  tcase_add_test(tc, test_trim_null_src);
  tcase_add_test(tc, test_trim_no_trim_needed);
  tcase_add_test(tc, test_trim_tabs_and_newlines);
  tcase_add_test(tc, test_trim_custom_empty_string);
  return tc;
}

Suite *strlen_suite(void) {
  Suite *s = suite_create("s21_string");

  suite_add_tcase(s, create_strlen_tcase());
  suite_add_tcase(s, create_strncpy_tcase());
  suite_add_tcase(s, create_strncmp_tcase());
  suite_add_tcase(s, create_strncat_tcase());
  suite_add_tcase(s, create_strchr_tcase());
  suite_add_tcase(s, create_strpbrk_tcase());
  suite_add_tcase(s, create_strrchr_tcase());
  suite_add_tcase(s, create_strstr_tcase());
  suite_add_tcase(s, create_strtok_tcase());
  suite_add_tcase(s, create_strcspn_tcase());
  suite_add_tcase(s, create_memchr_tcase());
  suite_add_tcase(s, create_memcmp_tcase());
  suite_add_tcase(s, create_memcpy_tcase());
  suite_add_tcase(s, create_memset_tcase());
  suite_add_tcase(s, create_strerror_tcase());
  suite_add_tcase(s, create_to_upper_tcase());
  suite_add_tcase(s, create_to_lower_tcase());
  suite_add_tcase(s, create_insert_tcase());
  suite_add_tcase(s, create_trim_tcase());

  return s;
}

int main(void) {
  int number_failed = 0;
  Suite *s;
  SRunner *sr;

  s = strlen_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
