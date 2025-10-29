#include <stdarg.h>  // библиотека чтобы работать с переменным количеством аргументов
#include <stdio.h>

#include "s21_string.h"

typedef struct {
  int minus;
  int plus;
  int space_bar;
} Flag;

typedef struct {
  Flag flags;
  int width;
  int precision;
  char length;
  char specifier;
} Format_info;
// МАРИЯ РАЗОБРАТЬСЯ!!!!!!!
int process_value(
    char **str, Format_info *info,
    va_list args);  // хер его знает на какое место эти функцию ставить в списке
int int_to_str(char **str, long long arg, int precision, int width, int is_int,
               Flag flags);
int func_for_width(char **str, int width, int i, int is_negative);
long long float_to_int(double arg, int precision);
int s_to_str(char **str, int precision, char *arg, int width,
             int is_flag_minus);
int for_flag_minus(char **str, int width, int is_int, int i, int space,
                   int is_negative, Flag flags);
int process_digits(char **str, int *arr, int i, int precision, int is_int,
                   int space);

// возращает количество записанных элементов
int specifier_processing(char **str, const char **format, va_list args);
void parse_flags(const char **new_ptr, Format_info *);
void parse_width(const char **new_ptr, Format_info *format_info);
int parse_precision(const char **new_ptr, Format_info *format_info);
void parse_length(const char **new_ptr, Format_info *format_info);
int parse_specifier(const char **new_ptr, Format_info *format_info);
int just_copy(char **str, const char **format);
int s21_sprintf(char *str, const char *format, ...);

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  int count = 0;

  while (*format) {
    if (*format == '%') {
      format++;
      count += specifier_processing(&str, &format, args);
    } else {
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

int specifier_processing(char **str, const char **format, va_list args) {
  int count = 0;
  const char *new_ptr = *format;

  Flag flags = {0, 0, 0};
  Format_info format_info = {flags, 0, 6, 0, '0'};

  //%[флаги][ширина][.точность][длина]спецификатор

  // надо все распарсить а потом обработать

  // если не валидный спецификатор то просто записываем строку как есть
  // аргумент не трогаем
  int is_precision = 0;
  parse_flags(&new_ptr, &format_info);
  parse_width(&new_ptr, &format_info);
  is_precision = parse_precision(&new_ptr, &format_info);
  parse_length(&new_ptr, &format_info);

  int correct_specifier = parse_specifier(&new_ptr, &format_info);
  if (correct_specifier) {
    if (((format_info.specifier == 's' || format_info.specifier == 'd' ||
          format_info.specifier == 'u') &&
         !is_precision))
      format_info.precision = 0;
    count = process_value(str, &format_info, args);
    *format = new_ptr;
  } else {
    new_ptr = *format;
    **str = '%';
    (*str)++;
    count = just_copy(str, format);
  }

  return count;
}

int process_value(char **str, Format_info *info, va_list args) {
  int count = 0;
  switch (info->specifier) {
    case 'c': {
      if (!info->flags.minus) count += func_for_width(str, info->width, 1, 0);
      **str = (char)va_arg(args, int);
      (*str)++;
      count += 1;
      if (info->flags.minus) count += func_for_width(str, info->width, 1, 0);
    } break;
    case 'd': {
      long arg;
      if (info->length == 'l') {
        arg = va_arg(args, long);
      } else if (info->length == 'h') {
        arg = (short)va_arg(args, int);
      } else
        arg = va_arg(args, int);
      count =
          int_to_str(str, arg, info->precision, info->width, 1, info->flags);
    } break;
    case 'f': {
      double arg = va_arg(args, double);
      long long int_arg = float_to_int(arg, info->precision);
      count = int_to_str(str, int_arg, info->precision, info->width, 0,
                         info->flags);
    } break;
    case 'u': {
      unsigned long arg;
      if (info->length == 'l') {
        arg = va_arg(args, unsigned long);
      } else if (info->length == 'h') {
        arg = (unsigned short)va_arg(args, int);
      } else
        arg = va_arg(args, unsigned int);
      count =
          int_to_str(str, arg, info->precision, info->width, 1, info->flags);
    } break;
    case 's': {
      char *arg = va_arg(args, char *);
      count =
          s_to_str(str, info->precision, arg, info->width, info->flags.minus);
    } break;
    case '%': {
      **str = '%';
      (*str)++;
      count = 1;
    } break;
  }
  return count;
}

int s_to_str(char **str, int precision, char *arg, int width,
             int is_flag_minus) {
  int size_str = 0;
  int count = 0;
  if (precision == 0) precision = 10000;
  int i = 0;
  while (arg[size_str] != '\0' && size_str < precision) size_str++;
  if (!is_flag_minus) count += func_for_width(str, width, size_str, 0);
  while (i < size_str) {
    **str = arg[i];
    (*str)++;
    i++;
    count++;
  }
  if (is_flag_minus) count += func_for_width(str, width, size_str, 0);
  return count;
}

long long float_to_int(double arg, int precision) {
  long long for_convert = 1;
  for (int i = 0; i < precision; i++) for_convert *= 10;
  double scaled = arg * for_convert;
  long long int_arg;
  if (scaled >= 0) {
    int_arg = (long long)(scaled + 0.5);
  } else {
    int_arg = (long long)(scaled - 0.5);
  }
  return int_arg;
}

int int_to_str(char **str, long long arg, int precision, int width, int is_int,
               Flag flags) {  // тут Бога нет...
  int count = 0;
  int i = 0;
  int space;
  int reserve;  // резервная precision для int
  int arr[100];
  int is_negative = 0;
  if (arg < 0) {
    arg = -arg;
    is_negative = 1;
  }
  do {
    arr[i] = arg % 10;
    arg /= 10;
    i++;
  } while (arg > 0);
  if (is_int) {  // танцы с бубном
    reserve = precision;
    precision = 0;
    space = reserve - i;
    if (space < 0)
      space = 0;  // обрабатываем когда точность int меньше чем сам int
  }
  if (!flags.minus)
    count += for_flag_minus(str, width, is_int, i, space, is_negative, flags);
  if (is_negative) {
    **str = '-';
    (*str)++;
    count++;
  } else if (flags.plus || flags.space_bar) {
    **str = flags.plus ? '+' : ' ';
    (*str)++;
    count++;
  }

  count += process_digits(str, arr, i, precision, is_int, space);

  if (flags.minus && width > precision)  // обратные танцы с бубном
    count += for_flag_minus(str, width, is_int, i, space, is_negative, flags);
  return count;
}

int process_digits(char **str, int *arr, int i, int precision, int is_int,
                   int space) {
  int count = 0;

  if (is_int) {
    // добавляем ведущие нули для точности
    int zeros = space;
    while (zeros-- > 0) {
      **str = '0';
      (*str)++;
      count++;
    }
  }

  for (int j = i - 1; j >= 0; j--) {
    if (!is_int && j == precision - 1) {
      **str = '.';
      (*str)++;
      count++;
    }
    **str = arr[j] + 48;
    (*str)++;
    count++;
  }

  return count;
}

int for_flag_minus(char **str, int width, int is_int, int i, int space,
                   int is_negative, Flag flags) {
  int count = 0;
  if (is_int) {
    int sign_length = 0;
    if (is_negative) {
      sign_length = 1;  // только минус
    } else if (flags.plus || flags.space_bar) {
      sign_length = 1;  // плюс или пробел
    }
    count += func_for_width(str, width, i + space + sign_length, 0);
  } else {
    int len = i;         // базовая длина числа
    if (!is_int) len++;  // добавляем точку для float
    if (is_negative || flags.plus || flags.space_bar) len++;  // знак

    count += func_for_width(str, width, len,
                            (is_negative + flags.plus + flags.space_bar) % 2);
  }
  return count;
}

int func_for_width(char **str, int width, int i,
                   int is_negative) {  // обработка ширины и точности для int
  int count = 0;
  int how_much_space = width - i;

  if (is_negative) how_much_space--;
  // if (precision > 0) how_much_space--;

  if (how_much_space < 0) how_much_space = 0;

  for (int j = 0; j < how_much_space; j++) {
    **str = ' ';
    (*str)++;
    count++;
  }
  return count;
}

void parse_flags(const char **new_ptr, Format_info *format_info) {
  while (**new_ptr == '-' || **new_ptr == '+' || **new_ptr == ' ') {
    switch (**new_ptr) {
      case '-': {
        format_info->flags.minus = 1;
        break;
      }
      case '+': {
        format_info->flags.plus = 1;
        break;
      }
      case ' ': {
        format_info->flags.space_bar = 1;
        break;
      }
      default:
        break;
    }
    (*new_ptr)++;
  }
}

void parse_width(const char **new_ptr, Format_info *format_info) {
  int width = 0;
  while ('0' <= **new_ptr && **new_ptr <= '9') {
    width = width * 10 + (int)(**new_ptr - '0');
    (*new_ptr)++;
  }
  format_info->width = width;
}

int parse_precision(const char **new_ptr, Format_info *format_info) {
  int is_precision = 0;
  if (**new_ptr == '.') {
    (*new_ptr)++;
    int precision = 0;
    while ('0' <= **new_ptr && **new_ptr <= '9') {
      precision = precision * 10 + (int)(**new_ptr - '0');
      (*new_ptr)++;
    }
    format_info->precision = precision;
    is_precision = 1;
  }
  return is_precision;
}

void parse_length(const char **new_ptr, Format_info *format_info) {
  if (**new_ptr == 'h') {
    format_info->length = 'h';
    (*new_ptr)++;
  } else if (**new_ptr == 'l') {
    format_info->length = 'l';
    (*new_ptr)++;
  }
}

int parse_specifier(const char **new_ptr, Format_info *format_info) {
  int flag = 1;
  switch (**new_ptr) {
    case 'c': {
      format_info->specifier = 'c';
      break;
    }
    case 'd': {
      format_info->specifier = 'd';
      break;
    }
    case 'f': {
      format_info->specifier = 'f';
      break;
    }
    case 's': {
      format_info->specifier = 's';
      break;
    }
    case 'u': {
      format_info->specifier = 'u';
      break;
    }
    case '%': {
      format_info->specifier = '%';
      break;
    }
    default: {
      flag = 0;
      break;
    }
  }
  if (flag) {
    (*new_ptr)++;
  }
  return flag;
}

int just_copy(char **str, const char **format) {
  int count = 0;
  while (**format && **format != '%') {
    **str = **format;
    (*str)++;
    (*format)++;
    count++;
  }
  return count;
}