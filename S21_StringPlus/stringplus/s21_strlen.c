#include "s21_string.h"

s21_size s21_strlen(const char* str) {
  s21_size count = 0;

  while (*(str + count) != '\0') {
    count++;
  }

  return count;
}
