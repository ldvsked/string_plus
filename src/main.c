#include"s21_string.h"
#include<stdio.h>
#include "s21_string.h"
#include <stdio.h>

int main(){
    char str[256];
    //double f = 356.888006;
    //unsigned int f = -300;
    s21_sprintf(str,"Abcd %s ffrrrsss","ABCDEF");
    printf("Abcd %s ffrrrsss\n","ABCDEF");

    printf("  %s",str);

    return 0;
}

