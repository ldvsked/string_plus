#include<check.h>
#include<stdio.h>
#include"../src/s21_string.h"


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

    // int result1 = sprintf(buffer1, "%5d%4s", 100, "per");
    // int result2 = s21_sprintf(buffer2, "%5d%4s", 100, "per");

    //ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);

} END_TEST

START_TEST(test_s21_sprintf_width_less){

    char buffer1[100];
    char buffer2[100];

    // int result1 = sprintf(buffer1, "%1d %2f%%", 100, 1.555);
    // int result2 = s21_sprintf(buffer2, "%1d %2f%%", 100, 1.555);

    // //ck_assert_int_eq(result1, result2);
    ck_assert_str_eq(buffer1, buffer2);

} END_TEST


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

    suite_add_tcase(s, tc);
    return s;

}

int main(){

    Suite *s = s21_sptintf_suite();
    SRunner *runner = srunner_create(s);

    srunner_run_all(runner, CK_NORMAL);
    int failed = srunner_ntests_failed(runner);
    srunner_free(runner);

    return failed == 0 ? 0 : 1;
}