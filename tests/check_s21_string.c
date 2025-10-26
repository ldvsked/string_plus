#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/s21_string.h"

START_TEST (test_s21_strlen) {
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

Suite * strlen_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("strlen");
    tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_s21_strlen);
    suite_add_tcase(s, tc_core);

    return s;
}

int main(void) {
    int number_failed = 0;
    Suite *s;
    SRunner *sr;

    s = strlen_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE); // CK_NORMAL
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

