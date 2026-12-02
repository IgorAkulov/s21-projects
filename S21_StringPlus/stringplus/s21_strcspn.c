#include <stdbool.h>

#include "s21_string.h"

s21_size s21_strcspn(const char *str1, const char *str2) {
  bool found = false;
  s21_size i = 0;
  while (found == false && str1[i] != '\0') {
    s21_size j = 0;
    while (found == false && str2[j] != '\0') {
      if (str2[j] == str1[i]) {
        found = true;
      } else {
        j++;
      }
    }
    if (found == false) {
      i++;
    }
  }
  return i;
}
