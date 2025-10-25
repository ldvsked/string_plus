#include <stdio.h>
#include "s21_string.h"

int main(){

    char str[256];
    float f = 356.654;
    s21_sprintf(str,"Abcd %f ffrrrsss",f);
    printf("Abcd %f ffrrrsss\n",f);

    printf("  %s",str);

    return 0;
}