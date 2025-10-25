# all:

clean:
	rm *.o *.a

test:
	cd ../tests && make test

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

s21_string.a: $(OBJS)
	ar rcs $@ $^
	ranlib $@

%.o: %.c s21_string.h
	gcc -c -Wall -Werror -Wextra $< -o $@


# gcov_report

