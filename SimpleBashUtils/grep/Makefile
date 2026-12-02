CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = s21_grep

.PHONY: all clean rebuild test format

all: $(TARGET)

$(TARGET): s21_grep.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGET)

rebuild: clean
	$(MAKE) all

test: $(TARGET)
	sh ../../tests/test_grep.sh busybox ./$(TARGET)

format:
	clang-format -style=Google -i *.c
