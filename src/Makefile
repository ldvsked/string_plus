all: s21_string.a test

clean:
	rm *.o *.a $(TEST_EXECUTABLE)

test:
	cd ../tests && make test

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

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
	gcc -c -Wall -Werror -Wextra $< -o $@

test: $(TEST_EXECUTABLE)
	@./$(TEST_EXECUTABLE)

$(TEST_EXECUTABLE): $(TEST_SOURCES) $(LIBRARY)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $(TEST_SOURCES) $(LIBRARY) $(LDFLAGS) -o $@


# gcov_report

