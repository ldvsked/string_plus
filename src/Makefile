CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_LIBS = -lcheck -lm -lpthread -lrt -lsubunit

SRCS = my_memchr.c my_memcmp.c my_memcpy.c my_memset.c \
       my_sprintf.c my_strchr.c my_strcspn.c my_strerror.c \
       my_strlen.c my_strncat.c my_strncmp.c my_strncpy.c \
       my_strpbrk.c my_strrchr.c my_strstr.c my_strtok.c my_to_lower.c my_to_upper.c my_trim.c my_insert.c

OBJS = $(SRCS:.c=.o)

all: my_string.a

test_string: my_string.a
	$(CC) $(CFLAGS) ../tests/check_my_string.c my_string.a -o test_string $(CHECK_LIBS)
	./test_string

test_sprintf: my_string.a
	$(CC) $(CFLAGS) ../tests/test_my_sprintf.c ../tests/test_my_sprintf_edge.c my_string.a -o test_sprintf $(CHECK_LIBS)
	./test_sprintf

test: test_string test_sprintf

%.o: %.c my_string.h
	$(CC) $(CFLAGS) -c $< -o $@

my_string.a: $(OBJS)
	ar rcs $@ $^
	ranlib $@

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $(SRCS)
	ar rcs my_string.a $(OBJS)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/check_my_string.c my_string.a -o test_string $(CHECK_LIBS)
	./test_string
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/test_my_sprintf.c ../tests/test_my_sprintf_edge.c my_string.a -o test_sprintf $(CHECK_LIBS)
	./test_sprintf
	gcovr -r . --html --html-details -o coverage.html
	@echo "Report was created: coverage.html"

valgrind: my_string.a
	$(CC) $(CFLAGS) ../tests/check_my_string.c my_string.a -o test_string $(CHECK_LIBS)
	valgrind --tool=memcheck --leak-check=yes --show-leak-kinds=all ./test_string

lint:
	clang-format -i *.c *.h ../tests/*.c

clean:
	rm -rf *.o *.a test_string test_sprintf
	rm -rf *.gcda *.gcno *.gcov
	rm -rf coverage*.html coverage*.css

.PHONY: all test test_string test_sprintf gcov_report valgrind lint clean