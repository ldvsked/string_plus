all: s21_string.a test

clean:
	rm *.o *.a $(TEST_EXECUTABLE)

test:
	cd ../tests && make test

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
GCOV_OBJS = $(SRCS:.c=_gcov.o)
TEST_DIR = ../tests
REPORT_DIR = report

all:
	s21_string.a

clean:
	rm -f *.o *.a *.out *.pch
test:
	cd $(TEST_DIR) && $(MAKE) test

CC = gcc
CFLAGS = -Wall -Wextra -Werror
LDFLAGS = -lcheck -lm -lpthread -lrt -lsubunit
SRC_DIR = ./
LIBRARY = s21_string.a

TEST_SOURCES = ../tests/check_s21_string.c
TEST_EXECUTABLE = ../tests/check_s21_string


s21_string.a: $(OBJS)
	ar rcs $@ $^
	ranlib $@

%.o: %.c s21_string.h
	$(CC) -c $(CFLAGS) $< -o $@

test: $(TEST_EXECUTABLE)
	@./$(TEST_EXECUTABLE)

$(TEST_EXECUTABLE): $(TEST_SOURCES) $(LIBRARY)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(TEST_SOURCES) $(LIBRARY) $(LDFLAGS) -o $@

%_gcov.o: %.c s21_string.h
	$(CC) -c $(CFLAGS) $(GCOV_FLAGS) $< -o $@

s21_string_gcov.a: $(GCOV_OBJS)
	ar rcs $@ $^
	ranlib $@

gcov_report: clean s21_string_gcov.a
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRCS) $(TEST_DIR)/*.c $(LDFLAGS) -o gcov_test ./gcov_test
	genhtml -o $(REPORT_DIR) coverage.info
	open $(REPORT_DIR)/index.html

lint:
	clang-format -i *.c *.h ../tests/*.c

.PHONY: test gcov_report clean lint
