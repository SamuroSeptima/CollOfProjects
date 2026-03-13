CC = gcc
CFLAGS = -Werror -Wextra -Wall -std=c11

all: s21_grep

s21_grep: s21_grep.o grep_fu.o
	$(CC) s21_grep.o grep_fu.o -o s21_grep

s21_grep.o: s21_grep.c grep_fu.c
	$(CC) -c $(CFLAGS) s21_grep.c grep_fu.c

grep_fu.o: s21_grep.c grep_fu.c
	$(CC) -c $(CFLAGS) s21_grep.c grep_fu.c

clang_check:
	clang-format -n ./*.c ./*.h

cppcheck:
	cppcheck *.c *.h

valgrind:
	valgrind --leak-check=full --log-file=valgrind_report.txt --errors-for-leak-kinds=all ./test_func_grep.sh

clean:
	rm -rf *.out *.o s21_grep