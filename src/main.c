#include <stdio.h>
#include "s21_string.h"

int main(){

    char str[256];
    //double f = -356.888006;
    int f = 300;
    s21_sprintf(str,"Abcd |%.6d| ffrrrsss",f);
    printf("Abcd |%.6d| ffrrrsss\n",f);

    printf("%s",str);

    return 0;
}