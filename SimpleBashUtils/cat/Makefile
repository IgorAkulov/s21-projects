CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

TARGETS = s21_cat_GNU s21_cat_busybox
TEST_MODE ?= full

.PHONY: all clean rebuild test test-gnu test-busybox

all: $(TARGETS)

s21_cat_GNU: s21_cat_GNU.c
	$(CC) $(CFLAGS) $< -o $@

s21_cat_busybox: s21_cat_busybox.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	$(RM) $(TARGETS)

rebuild: clean
	$(MAKE) all

test: test-gnu test-busybox

test-gnu: s21_cat_GNU
	bash ./test.sh ./s21_cat_GNU $(TEST_MODE) gnu

test-busybox: s21_cat_busybox
	bash ./test.sh ./s21_cat_busybox $(TEST_MODE) busybox
