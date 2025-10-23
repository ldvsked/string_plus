#include<s21_string.h>
#include<stdarg.h> // библиотека чтобы работать с переменным количеством аргументов

typedef struct {
    int minus;
    int plus;
    int space_bar;
} Flag;

typedef struct {
    Flag Flags;
    int width;
    int precision;
    int length;
    char specifier;
} Format_info;


// возращает количество записанных элементов
int specifier_processing(char **str, const char **format, va_list args);

int s21_sprintf(char *str, const char *format, ...){
    va_list args; // переменная для доступа к аргументам
    va_start(args, format); // инициализация, вторым аргументом подается последняя именнованный парамент перед ...

    int count = 0; // sprintf возращает количество записанных символов 

    while(*format){
        if (*format == '%'){
            format++;
            // по ссылке чтобы сдвигать значение указателя
            count += specifier_processing(&str, &format, args);
        }
        else {
            str[count++] = *format;
            format++;
        }
    }

    str[count] = '\0';    
    va_end(args);
    return count;
}

int specifier_processing(char **str, const char **format, va_list args){
    int count;

    int no_specifier = 1;

    char *new_format_ptr = *format;

    //%[флаги][ширина][.точность][длина]спецификатор
    
    //надо все распарсить а потом обработать

    //если не валидный спецификатор то просто записываем строку как есть
    //аргумент не трогаем

    parse_flags();
    parse_width(); 
    parse_precision();
    parse_length();
    int correct_specifier = parse_specifier();
    if (correct_specifier){
        сonflict();
        process_value();
    } else {
        just_copy();
    }

    return count;
}