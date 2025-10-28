CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra 
ADD = `pkg-config --cflags --libs check`

build_test: test_s21_sprintf.c
	$(CC) $(CFLAGS) test_s21_sprintf.c ../src/s21_string.a -o test $(ADD)


clean:
	rm -rf test