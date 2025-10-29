#include<check.h>
#include<stdio.h>
#include"../src/s21_string.h"
#include"test_s21_sprintf_edge_negative.h"


START_TEST(test_s21_sprintf_no_arguments) {
    char buffer1[100];
    char buffer2[100];

    //standart
    int result1 = sprintf(buffer1, "Hello world");

    //my
    int result2 = s21_sprintf(buffer2, "Hello world");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_c){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Hello %c21", 's');
    int result2 = s21_sprintf(buffer2, "Hello %c21", 's');

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_d){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Hello s%d", -21);
    int result2 = s21_sprintf(buffer2, "Hello s%d", -21);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST


START_TEST(test_s21_sprintf_f){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Hello s%f", 21.21);
    int result2 = s21_sprintf(buffer2, "Hello s%f", 21.21);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_s){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Hello %s 21", "school");
    int result2 = s21_sprintf(buffer2, "Hello %s 21", "school");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_u){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Hello s%d", 21);
    int result2 = s21_sprintf(buffer2, "Hello s%d", 21);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_percent){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "I want 100%%");
    int result2 = s21_sprintf(buffer2, "I want 100%%");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_comb){
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "I %ca%s %d%% for this", 'w', "nt", 100);
    int result2 = s21_sprintf(buffer2, "I %ca%s %d%% for this", 'w', "nt", 100);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
    
}
END_TEST

START_TEST(test_s21_sprintf_width){

    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%5d%4s", 100, "per");
    int result2 = s21_sprintf(buffer2, "%5d%4s", 100, "per");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);

} END_TEST

START_TEST(test_s21_sprintf_width_less){

    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%1d %2f%%", 100, 1.555);
    int result2 = s21_sprintf(buffer2, "%1d %2f%%", 100, 1.555);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);

} END_TEST

START_TEST(test_s21_sprintf_width_string) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%10s", "test");
    int result2 = s21_sprintf(buffer2, "%10s", "test");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_width_char) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%5c", 'A');
    int result2 = s21_sprintf(buffer2, "%5c", 'A');

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_precision_string) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%.3s", "abcdef");
    int result2 = s21_sprintf(buffer2, "%.3s", "abcdef");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_precision_float) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%.2f", 3.14159);
    int result2 = s21_sprintf(buffer2, "%.2f", 3.14159);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_precision_int) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%.5d", 42);
    int result2 = s21_sprintf(buffer2, "%.5d", 42);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_width_precision_comb) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%8.3s", "hello");
    int result2 = s21_sprintf(buffer2, "%8.3s", "hello");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_plus) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%+d", 123);
    int result2 = s21_sprintf(buffer2, "%+d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_space) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "% d", 456);
    int result2 = s21_sprintf(buffer2, "% d", 456);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_minus) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%-10s", "left");
    int result2 = s21_sprintf(buffer2, "%-10s", "left");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_minus_int) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%-6d", 789);
    int result2 = s21_sprintf(buffer2, "%-6d", 789);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_length_h) {
    char buffer1[100];
    char buffer2[100];

    short val = 32767;
    int result1 = sprintf(buffer1, "%hd", val);
    int result2 = s21_sprintf(buffer2, "%hd", val);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_length_l) {
    char buffer1[100];
    char buffer2[100];

    long val = 2147483647L;
    int result1 = sprintf(buffer1, "%ld", val);
    int result2 = s21_sprintf(buffer2, "%ld", val);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_length_l_float) {
    char buffer1[100];
    char buffer2[100];

    double val = 3.1415926535;
    int result1 = sprintf(buffer1, "%lf", val);
    int result2 = s21_sprintf(buffer2, "%lf", val);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_unsigned_int) {
    char buffer1[100];
    char buffer2[100];

    unsigned int val = 4294967295U;
    int result1 = sprintf(buffer1, "%u", val);
    int result2 = s21_sprintf(buffer2, "%u", val);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_comb_flags_width) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%+-10d", 123);
    int result2 = s21_sprintf(buffer2, "%+-10d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_comb_width_precision_int) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%8.5d", 42);
    int result2 = s21_sprintf(buffer2, "%8.5d", 42);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_comb_width_precision_float) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%10.3f", 3.14159);
    int result2 = s21_sprintf(buffer2, "%10.3f", 3.14159);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_zero_width) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%0d", 123);
    int result2 = s21_sprintf(buffer2, "%0d", 123);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_mixed_specifiers) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "Char: %c, Int: %d, Float: %.2f, String: %s", 'X', 100, 2.718, "test");
    int result2 = s21_sprintf(buffer2, "Char: %c, Int: %d, Float: %.2f, String: %s", 'X', 100, 2.718, "test");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_large_width) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%20d", 12345);
    int result2 = s21_sprintf(buffer2, "%20d", 12345);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_plus_float) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%+f", 3.14);
    int result2 = s21_sprintf(buffer2, "%+f", 3.14);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_flag_space_float) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "% f", 2.718);
    int result2 = s21_sprintf(buffer2, "% f", 2.718);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_precision_zero_float) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%.0f", 5.0);
    int result2 = s21_sprintf(buffer2, "%.0f", 5.0);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_unsigned_with_width) {
    char buffer1[100];
    char buffer2[100];

    unsigned int val = 12345;
    int result1 = sprintf(buffer1, "%10u", val);
    int result2 = s21_sprintf(buffer2, "%10u", val);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_char_with_flags) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%-5c", 'Z');
    int result2 = s21_sprintf(buffer2, "%-5c", 'Z');

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_multiple_percent) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "100%% complete: %d%%", 75);
    int result2 = s21_sprintf(buffer2, "100%% complete: %d%%", 75);

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_s21_sprintf_complex_combination) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%-10.2f %+5d %.3s", 123.456, -42, "hello");
    int result2 = s21_sprintf(buffer2, "%-10.2f %+5d %.3s", 123.456, -42, "hello");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST


START_TEST(test_s21_sprintf_empty_string) {
    char buffer1[100];
    char buffer2[100];

    int result1 = sprintf(buffer1, "%s", "");
    int result2 = s21_sprintf(buffer2, "%s", "");

    ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

Suite *s21_sptintf_suite(void){

    Suite *s = suite_create("s21_sprintf");
    TCase *tc = tcase_create("Positive");

    tcase_add_test(tc, test_s21_sprintf_no_arguments);
    tcase_add_test(tc, test_s21_sprintf_c);
    tcase_add_test(tc, test_s21_sprintf_d);
    tcase_add_test(tc, test_s21_sprintf_f);
    tcase_add_test(tc, test_s21_sprintf_s);
    tcase_add_test(tc, test_s21_sprintf_u);
    tcase_add_test(tc, test_s21_sprintf_percent);
    tcase_add_test(tc, test_s21_sprintf_comb);
    tcase_add_test(tc, test_s21_sprintf_width);
    tcase_add_test(tc, test_s21_sprintf_width_less);

     tcase_add_test(tc, test_s21_sprintf_width_string);
    tcase_add_test(tc, test_s21_sprintf_width_char);
    tcase_add_test(tc, test_s21_sprintf_precision_string);
    tcase_add_test(tc, test_s21_sprintf_precision_float);
    tcase_add_test(tc, test_s21_sprintf_precision_int);
    tcase_add_test(tc, test_s21_sprintf_width_precision_comb);
    tcase_add_test(tc, test_s21_sprintf_flag_plus);
    tcase_add_test(tc, test_s21_sprintf_flag_space);
    tcase_add_test(tc, test_s21_sprintf_flag_minus);
    tcase_add_test(tc, test_s21_sprintf_flag_minus_int);
    tcase_add_test(tc, test_s21_sprintf_length_h);
    tcase_add_test(tc, test_s21_sprintf_length_l);
    tcase_add_test(tc, test_s21_sprintf_length_l_float);
    tcase_add_test(tc, test_s21_sprintf_unsigned_int);
    tcase_add_test(tc, test_s21_sprintf_comb_flags_width);
    tcase_add_test(tc, test_s21_sprintf_comb_width_precision_int);
    tcase_add_test(tc, test_s21_sprintf_comb_width_precision_float);
    tcase_add_test(tc, test_s21_sprintf_zero_width);
    tcase_add_test(tc, test_s21_sprintf_mixed_specifiers);
    tcase_add_test(tc, test_s21_sprintf_large_width);
    tcase_add_test(tc, test_s21_sprintf_flag_plus_float);
    tcase_add_test(tc, test_s21_sprintf_flag_space_float);
    tcase_add_test(tc, test_s21_sprintf_precision_zero_float);
    tcase_add_test(tc, test_s21_sprintf_unsigned_with_width);
    tcase_add_test(tc, test_s21_sprintf_char_with_flags);
    tcase_add_test(tc, test_s21_sprintf_multiple_percent);
    tcase_add_test(tc, test_s21_sprintf_complex_combination);
    tcase_add_test(tc, test_s21_sprintf_empty_string);

    suite_add_tcase(s, tc);
    return s;

}

int main(){

    Suite *s = s21_sptintf_suite();
    Suite* s_edge = s21_sprintf_edge_negative_suite();

    SRunner *runner = srunner_create(s);
    srunner_add_suite(runner, s_edge);

    srunner_run_all(runner, CK_NORMAL);
    int failed = srunner_ntests_failed(runner);
    srunner_free(runner);

    return failed == 0 ? 0 : 1;
}