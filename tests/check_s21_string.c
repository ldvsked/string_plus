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

  // n > dst - не влезает, копируем то что вмещается. пытаемся скопировать всю
  // строку
  char s21_dest3[2];
  char native_dest3[2];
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
  const char* str = "Hello, world!";

  char* result1 = s21_strchr(str, 'H');
  char* result2 = strchr(str, 'H');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_found_middle) {
  const char* str = "Hello, world!";

  char* result1 = s21_strchr(str, 'o');
  char* result2 = strchr(str, 'o');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_found_last) {
  const char* str = "Hello, world!";

  char* result1 = s21_strchr(str, '!');
  char* result2 = strchr(str, '!');

  ck_assert_ptr_eq(result1, result2);
}
END_TEST

START_TEST(test_strchr_not_found) {
  const char* str = "Hello, world!";

  char* result1 = s21_strchr(str, 'z');
  char* result2 = strchr(str, 'z');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_null(result1);
}
END_TEST

START_TEST(test_strchr_null_terminator) {
  const char* str = "Hello";

  char* result1 = s21_strchr(str, '\0');
  char* result2 = strchr(str, '\0');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_nonnull(result1);
}
END_TEST

START_TEST(test_strchr_empty_string) {
  const char* str = "";

  char* result1 = s21_strchr(str, 'a');
  char* result2 = strchr(str, 'a');

  ck_assert_ptr_eq(result1, result2);
  ck_assert_ptr_null(result1);
}
END_TEST

START_TEST(test_s21_strpbrk) {
  const char* str1 = "Hello, world!";
  const char* str2 = "abcde";
  char* s21_result;
  char* native_result;

  s21_result = s21_strpbrk(str1, str2);
  native_result = strpbrk(str1, str2);
  ck_assert_ptr_eq(s21_result, native_result);

  const char* str3 = "12345";
  const char* str4 = "xyz";
  s21_result = s21_strpbrk(str3, str4);
  native_result = strpbrk(str3, str4);
  ck_assert_ptr_eq(s21_result, native_result);
}

START_TEST(test_s21_strrchr) {
  const char* str = "Hello, world!";
  char* s21_result;
  char* native_result;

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
  const char* haystack = "Hello, world!";
  const char* needle1 = "world";
  const char* needle2 = "lo";
  const char* needle3 = "xyz";
  const char* needle4 = "";
  char* s21_result;
  char* native_result;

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

Suite* strlen_suite(void) {
  Suite* s;
  TCase* tc_strlen;
  TCase* tc_strncpy;
  TCase* tc_strncmp;
  TCase* tc_strncat;
  TCase* tc_strchr;
  TCase* tc_strpbrk;
  TCase* tc_strrchr;
  TCase* tc_strstr;

  s = suite_create("s21_string");

  tc_strlen = tcase_create("strlen");
  tcase_add_test(tc_strlen, test_s21_strlen);
  suite_add_tcase(s, tc_strlen);

  tc_strncpy = tcase_create("strncpy");
  tcase_add_test(tc_strncpy, test_s21_strncpy);
  suite_add_tcase(s, tc_strncpy);

  tc_strncmp = tcase_create("strncmp");
  tcase_add_test(tc_strncmp, test_s21_strncmp);
  suite_add_tcase(s, tc_strncmp);

  tc_strncat = tcase_create("strncat");
  tcase_add_test(tc_strncat, test_s21_strncat);
  suite_add_tcase(s, tc_strncat);

  tc_strchr = tcase_create("strchr");
  tcase_add_test(tc_strchr, test_strchr_found_first);
  tcase_add_test(tc_strchr, test_strchr_found_middle);
  tcase_add_test(tc_strchr, test_strchr_found_last);
  tcase_add_test(tc_strchr, test_strchr_not_found);
  tcase_add_test(tc_strchr, test_strchr_null_terminator);
  tcase_add_test(tc_strchr, test_strchr_empty_string);
  tcase_add_test(tc_strchr, test_strchr_found_first);
  suite_add_tcase(s, tc_strchr);

  tc_strpbrk = tcase_create("strpbrk");
  tcase_add_test(tc_strpbrk, test_s21_strpbrk);
  suite_add_tcase(s, tc_strpbrk);

  tc_strrchr = tcase_create("strrchr");
  tcase_add_test(tc_strrchr, test_s21_strrchr);
  suite_add_tcase(s, tc_strrchr);

  tc_strstr = tcase_create("strstr");
  tcase_add_test(tc_strstr, test_s21_strstr);
  suite_add_tcase(s, tc_strstr);

  return s;
}

int main(void) {
  int number_failed = 0;
  Suite* s;
  SRunner* sr;

  s = strlen_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
