CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
TEST_PATH = testing

all: s21_cat

test:
	$(CC) $(CFLAGS) $(TEST_PATH)/test.c -o s21_cat_test

s21_cat: s21_cat.o ascii.o
	$(CC) s21_cat.o ascii.o -o s21_cat

s21_cat.o: s21_cat.c ascii.c
	$(CC) -c $(CFLAGS) s21_cat.c ascii.c

ascii.o: ascii.c s21_cat.c
	$(CC) -c $(CFLAGS) ascii.c s21_cat.c

clang_check:
	clang-format -n ./*.c ./*.h

cppcheck:
	cppcheck *.c *.h

clean:
	rm -rf *.out *.o s21_cat