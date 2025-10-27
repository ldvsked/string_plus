#include"s21_string.h"
#include<stdio.h>

int main(){
    char str[256];
    s21_sprintf(str, "%-081900.0687ld%2hld");
    printf("%s", str);

    // printf("=====\n");
    // printf("%d\n", format_info.flags.minus);
    // printf("%d\n", format_info.flags.plus);
    // printf("%d\n", format_info.flags.space_bar);
    // printf("%d\n", format_info.width);
    // printf("%d\n", format_info.precision);
    // printf("%c\n", format_info.length);
    // printf("%c\n", format_info.specifier);
    // printf("%d\n", correct_specifier);
    // printf("=====\n");

    return 0;
}