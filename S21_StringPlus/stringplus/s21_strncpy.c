#include "s21_string.h"

char *s21_strncpy(char *dest, const char *src, s21_size n) {
  s21_size i = 0;
  while (i < n && src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }
  while (i < n) {
    dest[i] = '\0';
    i++;
  }

  return dest;
}
