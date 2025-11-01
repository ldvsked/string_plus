CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_LIBS = -lcheck -lm -lpthread -lrt -lsubunit

all: s21_string.a build_test

test: build_test
	./test

build_test: ../tests/test_s21_sprintf.c ../tests/test_s21_sprintf_edge.c
	$(CC) $(CFLAGS) ../tests/test_s21_sprintf_edge.c ../tests/test_s21_sprintf.c s21_string.a -o test $(CHECK_LIBS)

s21_sprintf.o: s21_sprintf.c s21_string.h
	$(CC) $(CFLAGS) -c s21_sprintf.c -o s21_sprintf.o

s21_string.a: s21_sprintf.o
	ar rcs s21_string.a s21_sprintf.o

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c s21_sprintf.c -o s21_sprintf.o
	ar rcs s21_string.a s21_sprintf.o
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/test_s21_sprintf_edge.c ../tests/test_s21_sprintf.c s21_string.a -o test $(CHECK_LIBS)
	./test
	gcovr -r . --html --html-details -o coverage.html
	@echo "Report was created"

valgrind: s21_string.a build_test
	valgrind --tool=memcheck --leak-check=yes ./test

clean:
	rm -rf s21_sprintf.o
	rm -rf s21_string.a
	rm -rf test
	rm -rf *.gcda *.gcno
	rm -rf *.html
	rm -rf *.css
	rm -rf *.gcov
