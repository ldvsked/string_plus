CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

all: test

test: s21_string.a main.c
	$(CC) $(CFLAGS) main.c s21_string.a -o test

s21_sprintf.o: s21_sprintf.c s21_string.h
	$(CC) $(CFLAGS) -c s21_sprintf.c -o s21_sprintf.o

s21_string.a: s21_sprintf.o
	ar rcs s21_string.a s21_sprintf.o

clean:
	rm -rf s21_sprintf.o
	rm -rf s21_string.a
	rm -rf test