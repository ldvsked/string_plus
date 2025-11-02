CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_LIBS = -lcheck -lm -lpthread -lrt -lsubunit

SRCS = s21_memchr.c s21_memcmp.c s21_memcpy.c s21_memset.c \
       s21_sprintf.c s21_strchr.c s21_strcspn.c s21_strerror.c \
       s21_strlen.c s21_strncat.c s21_strncmp.c s21_strncpy.c \
       s21_strpbrk.c s21_strrchr.c s21_strstr.c s21_strtok.c s21_to_lower.c s21_to_upper.c s21_trim.c s21_insert.c

OBJS = $(SRCS:.c=.o)

all: s21_string.a

test_string: s21_string.a
	$(CC) $(CFLAGS) ../tests/check_s21_string.c s21_string.a -o test_string $(CHECK_LIBS)
	./test_string

test_sprintf: s21_string.a
	$(CC) $(CFLAGS) ../tests/test_s21_sprintf.c ../tests/test_s21_sprintf_edge.c s21_string.a -o test_sprintf $(CHECK_LIBS)
	./test_sprintf

test: test_string test_sprintf

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

s21_string.a: $(OBJS)
	ar rcs $@ $^
	ranlib $@

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $(SRCS)
	ar rcs s21_string.a $(OBJS)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/check_s21_string.c s21_string.a -o test_string $(CHECK_LIBS)
	./test_string
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/test_s21_sprintf.c ../tests/test_s21_sprintf_edge.c s21_string.a -o test_sprintf $(CHECK_LIBS)
	./test_sprintf
	gcovr -r . --html --html-details -o coverage.html
	@echo "Report was created: coverage.html"

valgrind: s21_string.a
	$(CC) $(CFLAGS) ../tests/check_s21_string.c s21_string.a -o test_string $(CHECK_LIBS)
	valgrind --tool=memcheck --leak-check=yes --show-leak-kinds=all ./test_string

lint:
	clang-format-18 -i *.c *.h ../tests/*.c

clean:
	rm -rf *.o *.a test_string test_sprintf
	rm -rf *.gcda *.gcno *.gcov
	rm -rf coverage*.html coverage*.css

.PHONY: all test test_string test_sprintf gcov_report valgrind lint clean
