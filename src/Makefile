CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
ADD = `pkg-config --cflags --libs check`

all: test

test: s21_string.a build_test
	./test

build_test : ../tests/test_s21_sprintf.c ../tests/test_s21_sprintf_edge_negative.c
	$(CC) $(CFLAGS) ../tests/test_s21_sprintf_edge_negative.c ../tests/test_s21_sprintf.c s21_string.a -o test $(ADD)

s21_sprintf.o: s21_sprintf.c s21_string.h
	$(CC) $(CFLAGS) -c s21_sprintf.c -o s21_sprintf.o

s21_string.a: s21_sprintf.o
	ar rcs s21_string.a s21_sprintf.o

clean:
	rm -rf s21_sprintf.o
	rm -rf s21_string.a
	rm -rf test
