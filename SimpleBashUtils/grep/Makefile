CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGETS = s21_grep_GNU s21_grep

.PHONY: all clean rebuild test test-gnu test-busybox format

all: $(TARGETS)

s21_grep_GNU: s21_grep_GNU.c
	$(CC) $(CFLAGS) $< -o $@

s21_grep: s21_grep_busybox.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	$(RM) $(TARGETS)

rebuild: clean
	$(MAKE) all

test: test-gnu test-busybox

test-gnu: s21_grep_GNU
	sh ./test.sh gnu ./s21_grep_GNU

test-busybox: s21_grep
	sh ./test.sh busybox ./s21_grep

format:
	clang-format -style=Google -i *.c
