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


// Негативный тест 1: NULL буфер
START_TEST(test_s21_sprintf_null_buffer) {
    int result = s21_sprintf(NULL, "%d", 42);
    ck_assert_int_lt(result, 0);
} END_TEST

// Негативный тест 2: NULL формат
START_TEST(test_s21_sprintf_null_format) {
    char buffer[50];
    int result = s21_sprintf(buffer, NULL);
    ck_assert_int_lt(result, 0);
} END_TEST

// Негативный тест 3: Некорректный спецификатор (только s21_sprintf)
START_TEST(test_s21_sprintf_invalid_specifier) {
    char buffer[50];
    int result = s21_sprintf(buffer, "%q", 42);
    ck_assert_int_lt(result, 0); // функция должна вернуть ошибку
} END_TEST

// Негативный тест 4: Несоответствие аргументов (меньше аргументов)
START_TEST(test_s21_sprintf_missing_argument) {
    char buffer[50];
    int result = s21_sprintf(buffer, "%d %d", 42);
    ck_assert_int_lt(result, 0);
} END_TEST

// Негативный тест 5: Несоответствие аргументов (неправильный тип)
START_TEST(test_s21_sprintf_wrong_argument_type) {
    char buffer[50];
    int result = s21_sprintf(buffer, "%d", "string");
    ck_assert_int_lt(result, 0);
} END_TEST

// Негативный тест 6: Пустой формат
START_TEST(test_s21_sprintf_empty_format) {
    char buffer[50];
    int result = s21_sprintf(buffer, "");
    ck_assert_int_eq(result, 0); // пустой формат возвращает 0
} END_TEST

// Негативный тест 7: Формат только с %
START_TEST(test_s21_sprintf_only_percent) {
    char buffer[50];
    int result = s21_sprintf(buffer, "%");
    ck_assert_int_lt(result, 0);
} END_TEST

// Негативный тест 8: Ограничение ширины слишком большое
START_TEST(test_s21_sprintf_large_width) {
    char buffer[2000]; // увеличенный буфер
    int result = s21_sprintf(buffer, "%1000d", 42);
    ck_assert_int_gt(result, 0); // функция должна вернуть длину строки
} END_TEST

// Негативный тест 9: NULL строка
START_TEST(test_s21_sprintf_null_string) {
    char buffer[50];
    char *str = NULL;
    int result = s21_sprintf(buffer, "%s", str);
    ck_assert_int_gt(result, 0); // функция должна корректно обработать NULL
} END_TEST

// Негативный тест 10: Спецсимволы в формате (только s21_sprintf)
START_TEST(test_s21_sprintf_invalid_format_chars) {
    char buffer[50];
    int result = s21_sprintf(buffer, "%\x01d", 42);
    ck_assert_int_lt(result, 0); // функция должна вернуть ошибку
} END_TEST

// Создание suite для edge cases
Suite* s21_sprintf_edge_negative_suite(void) {
    Suite* suite_edge_negative = suite_create("s21_sprintf_edge_negative");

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

    TCase* tc_neg = tcase_create("Negative");
    tcase_add_test(tc_neg, test_s21_sprintf_null_buffer);
    tcase_add_test(tc_neg, test_s21_sprintf_null_format);
    tcase_add_test(tc_neg, test_s21_sprintf_invalid_specifier);
    tcase_add_test(tc_neg, test_s21_sprintf_missing_argument);
    tcase_add_test(tc_neg, test_s21_sprintf_wrong_argument_type);
    tcase_add_test(tc_neg, test_s21_sprintf_empty_format);
    tcase_add_test(tc_neg, test_s21_sprintf_only_percent);
    tcase_add_test(tc_neg, test_s21_sprintf_large_width);
    tcase_add_test(tc_neg, test_s21_sprintf_null_string);
    tcase_add_test(tc_neg, test_s21_sprintf_invalid_format_chars);

    suite_add_tcase(suite_edge_negative, tc);
    suite_add_tcase(suite_edge_negative, tc_neg);
    return suite_edge_negative;
}
