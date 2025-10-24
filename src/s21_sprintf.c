#include"s21_string.h"
#include<stdarg.h> // библиотека чтобы работать с переменным количеством аргументов
#include <stdio.h>


typedef struct {
    int minus;
    int plus;
    int space_bar;
} Flag;

typedef struct {
    Flag flags;
    int width;
    int precision;
    int length;
    char specifier;
} Format_info;


// возращает количество записанных элементов
int specifier_processing(char **str, const char **format, va_list args);
void parse_flags(const char **new_ptr, Format_info* );
void parse_width(const char **new_ptr, Format_info* format_info);
void parse_precision(const char **new_ptr, Format_info* format_info);
void parse_length(const char **new_ptr, Format_info* format_info);
int parse_specifier(const char **new_ptr, Format_info* format_info);
int just_copy(char **str, const char **format);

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
            *str = *format;
            str++;
            count++;
            format++;
        }
    }

    *str = '\0';    
    va_end(args);
    return count;
}

int specifier_processing(char **str, const char **format, va_list args){
    int count = 0;

    const char *new_ptr = *format;

    // Просто используем args чтобы компилятор не ругался
    (void)args;  // Это убирает предупреждение

    Flag flags = {0, 0, 0};
    Format_info format_info = {flags, 0, 0, 0, '0'};

    //%[флаги][ширина][.точность][длина]спецификатор
    
    //надо все распарсить а потом обработать

    //если не валидный спецификатор то просто записываем строку как есть
    //аргумент не трогаем

    parse_flags(&new_ptr, &format_info);
    parse_width(&new_ptr, &format_info); 
    parse_precision(&new_ptr, &format_info);
    parse_length(&new_ptr, &format_info);

    int correct_specifier = parse_specifier(&new_ptr,&format_info);
    
    if (correct_specifier){
        //сonflict();
        // когда не хватает аргументов надо -1 вернуть
        // когда ошибка в кодировке например %ls нереально преобразовать в такое
        //count = process_value();
        *format = new_ptr;
    } else {
        new_ptr = *format; // сдвигаем на начало
        **str = '%';
        (*str)++;
        count = just_copy(str, format);
    }
    
    return count;
}

void parse_flags(const char **new_ptr, Format_info* format_info){
    
    while(**new_ptr == '-' || **new_ptr == '+' || **new_ptr == ' '){

        switch(**new_ptr){
            case '-':{
                format_info -> flags.minus = 1;
                break;
            }
            case '+':{
                format_info -> flags.plus = 1;
                break;
            }                
            case ' ':{
                format_info -> flags.space_bar = 1;
                break;
            }
            default:
                break;
        }
        (*new_ptr)++;
    }
}

void parse_width(const char **new_ptr, Format_info* format_info){
    int width = 0;
    while ('0' <= **new_ptr && **new_ptr <= '9'){
        width = width * 10 + (int)(**new_ptr - '0');
        (*new_ptr)++;
    }
    format_info -> width = width;
}

void parse_precision(const char **new_ptr, Format_info* format_info){
    if (**new_ptr == '.'){
        (*new_ptr)++;
        int precision = 0;
        while ('0' <= **new_ptr && **new_ptr <= '9'){
            precision = precision * 10 + (int)(**new_ptr - '0');
            (*new_ptr)++;
        }
        format_info -> precision = precision;
    }
}

void parse_length(const char **new_ptr, Format_info* format_info){
    if (**new_ptr == 'h'){
        format_info -> length = 'h';
    } else if (**new_ptr == 'l'){
        format_info -> length = 'l';
    }
    (*new_ptr)++;
}

int parse_specifier(const char **new_ptr, Format_info* format_info){
    int flag = 1;
    switch (**new_ptr){
        case 'c':{
            format_info -> specifier = 'c';
            break;
        }
        case 'd':{
            format_info -> specifier = 'd';
            break;
        }
        case 'f':{
            format_info -> specifier = 'f';
            break;
        }
        case 's':{
            format_info -> specifier = 's';
            break;
        }
        case 'u':{
            format_info -> specifier = 'u';
            break;
        }
        case '%':{
            format_info -> specifier = '%';
            break;
        }
        default:{
            flag = 0;
            break;
        }
    }
    if (flag){
        (*new_ptr)++;
    }
    return flag;
}


int just_copy(char **str, const char **format){
    int count = 0;
    while (**format && **format != '%'){
        **str = **format;
        (*str)++;
        (*format)++;
        count++;
    }
    return count;
}