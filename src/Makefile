# all:

clean:
	rm *.o *.a

test:
	cd ../tests && make test

# флаг -c скипает стадию линковки, поскольку линковка подразумевает наличие main()
s21_string.a:
	gcc -c -Wall -Werror -Wextra *.h -o s21_string.o
	ar rcs $@ s21_string.o 
	ranlib $@

# gcov_report