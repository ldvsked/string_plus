#include <check.h>
#include "../src/s21_string.h"
#include <stdio.h>

// Тест 1: комбинация флагов + ширина + точность для int
START_TEST(test_s21_sprintf_edge_flags_width_precision_int) {
    char buffer1[100], buffer2[100];
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wformat"
    int result1 = sprintf(buffer1, "%-+ 10.5d", 42);
    #pragma GCC diagnostic pop
    int result2 = s21_sprintf(buffer2, "%-+ 10.5d", 42);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 2: отрицательное число с флагом +
START_TEST(test_s21_sprintf_edge_neg_plus_int) {
    char buffer1[100], buffer2[100];
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wformat"
    int result1 = sprintf(buffer1, "%+d", 123);
    #pragma GCC diagnostic pop
    int result2 = s21_sprintf(buffer2, "%+d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 3: нули с минусом (width больше длины)
START_TEST(test_s21_sprintf_edge_minus_zero_fn) {
    char buffer1[100], buffer2[100];
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wformat"
    int result1 = sprintf(buffer1, "%-010d", 42);
    #pragma GCC diagnostic pop
    int result2 = s21_sprintf(buffer2, "%-010d", 42);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 4: ширина меньше длины числа
START_TEST(test_s21_sprintf_edge_width_less_int) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%2d", 12345);
    int result2 = s21_sprintf(buffer2, "%2d", 12345);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 5: точность больше числа цифр
START_TEST(test_s21_sprintf_edge_precision_int) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%.8d", 123);
    int result2 = s21_sprintf(buffer2, "%.8d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 6: флаг пробел с положительным числом
START_TEST(test_s21_sprintf_edge_space_flag) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "% d", 123);
    int result2 = s21_sprintf(buffer2, "% d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 7: float с точностью 0
START_TEST(test_s21_sprintf_edge_float_precision_zero) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%.0f", 3.14);
    int result2 = s21_sprintf(buffer2, "%.0f", 3.14);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 8: строка с шириной меньше длины
START_TEST(test_s21_sprintf_edge_width_less_string) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%2s", "Hello");
    int result2 = s21_sprintf(buffer2, "%2s", "Hello");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 9: символ с флагом минус и шириной
START_TEST(test_s21_sprintf_edge_char_minus_width) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%-5c", 'A');
    int result2 = s21_sprintf(buffer2, "%-5c", 'A');

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST

// Тест 10: unsigned int с шириной и точностью
START_TEST(test_s21_sprintf_edge_unsigned_width_precision) {
    char buffer1[100], buffer2[100];
    int result1 = sprintf(buffer1, "%10.5u", 123);
    int result2 = s21_sprintf(buffer2, "%10.5u", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
} END_TEST


// Создание suite для edge cases
Suite* s21_sprintf_edge_suite(void) {
    Suite* suite_edge= suite_create("s21_sprintf_edge_negative");

    TCase* tc = tcase_create("Edge");
    tcase_add_test(tc, test_s21_sprintf_edge_flags_width_precision_int);
    tcase_add_test(tc, test_s21_sprintf_edge_neg_plus_int);
    tcase_add_test(tc, test_s21_sprintf_edge_minus_zero_fn);
    tcase_add_test(tc, test_s21_sprintf_edge_width_less_int);
    tcase_add_test(tc, test_s21_sprintf_edge_precision_int);
    tcase_add_test(tc, test_s21_sprintf_edge_space_flag);
    tcase_add_test(tc, test_s21_sprintf_edge_float_precision_zero);
    tcase_add_test(tc, test_s21_sprintf_edge_width_less_string);
    tcase_add_test(tc, test_s21_sprintf_edge_char_minus_width);
    tcase_add_test(tc, test_s21_sprintf_edge_unsigned_width_precision);

    suite_add_tcase(suite_edge, tc);
    
    return suite_edge;
}
