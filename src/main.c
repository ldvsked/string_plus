#include <stdio.h>

int main(){

    char str[256];

    sprintf(str, "%f", 'c');

    printf("%s", str);
    

    return 0;
}