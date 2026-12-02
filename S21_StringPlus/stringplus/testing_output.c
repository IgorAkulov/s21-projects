#include <stdio.h>
#include <string.h>

#include "s21_string.h"

void strncpy_test_with_zero(const char *strncpy_dest, s21_size size) {
  for (s21_size i = 0; i < size; i++) {
    if (strncpy_dest[i] == '\0') {
      printf("\\0 ");
    } else {
      printf("%c ", strncpy_dest[i]);
    }
  }
  printf("\n");
}

void strncpy_dest_default(char *strncpy_dest, char *strncpy_dest2) {
  strcpy(strncpy_dest, "123456789");
  strcpy(strncpy_dest2, "123456789");
}

void strncpy_test(char *strncpy_dest, char *strncpy_dest2, s21_size n,
                  const char *string, s21_size size) {
  strncpy(strncpy_dest, string, n);
  s21_strncpy(strncpy_dest2, string, n);
  strncpy_test_with_zero(strncpy_dest, size);
  strncpy_test_with_zero(strncpy_dest2, size);
  printf("%s\n", memcmp(strncpy_dest, strncpy_dest2, size) == 0
                     ? "Побайтовое сравнение: PASS"
                     : "Побайтовое сравнение: FAIL");
  strncpy_dest_default(strncpy_dest, strncpy_dest2);
}

void strcspn_test(const char *str1, const char *str2, const char *description) {
  size_t original = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);

  printf("%s\n", description);
  printf("Оригинал: %zu\n", original);
  printf("Наша версия: %zu\n", result);
  printf("Автоматическое сравнение: %s\n",
         original == result ? "PASS" : "FAIL");
}

int main() {
  size_t num;
  s21_size num2;
  char strncpy_dest[10] = "123456789";
  char strncpy_dest2[10] = "123456789";

  const char *str = "Hello wolrd!";

  // strncpy test
  printf("\nSTRNCPY ПРОВЕРКА:\n");
  printf("Стандартные dest (обновляются после каждого теста): %s, %s\n",
         strncpy_dest, strncpy_dest2);
  printf(
      "STRNCPY ПРОВЕРКА С НУЛЯМИ (Переписать 7 символов Hello в dest 10 "
      "символов, т.е. дополнить двумя нулями):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 7, "Hello", 10);
  printf(
      "STRNCPY ПРОВЕРКА С НУЛЯМИ (Переписать Hello в dest 10 символов, т.е. "
      "точное совпадение длины):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 5, "Hello", 10);
  printf(
      "STRNCPY ПРОВЕРКА С НУЛЯМИ (Переписать 3 символа Hello в dest 10 "
      "символов, т.е. неполное копирование):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 3, "Hello", 10);
  printf("STRNCPY ПРОВЕРКА С НУЛЯМИ (Переписать 0 символов):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 0, "Hello", 10);
  printf(
      "STRNCPY ПРОВЕРКА С НУЛЯМИ (Переписать пустую строку в 5 символов):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 5, "", 10);
  printf("STRNCPY ПРОВЕРКА С НУЛЯМИ (Нулевой символ внутри src ab\\0cd):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 5, "ab\0cd", 10);
  printf(
      "STRNCPY ПРОВЕРКА С НУЛЯМИ (Копирование Hello World в dest 10 символов, "
      "т.е. заполняем dest):\n");
  strncpy_test(strncpy_dest, strncpy_dest2, 10, "Hello World", 10);

  // strcspn test
  printf("\nSTRCSPN ПРОВЕРКА:\n");

  strcspn_test("Hello", "ol", "СОВПАДЕНИЕ В СЕРЕДИНЕ");
  strcspn_test("Hello", "H", "СОВПАДЕНИЕ ПЕРВОГО СИМВОЛА");
  strcspn_test("Hello", "o", "СОВПАДЕНИЕ ПОСЛЕДНЕГО СИМВОЛА");
  strcspn_test("Hello", "xyz", "НЕТ СОВПАДЕНИЙ");
  strcspn_test("Hello", "", "ПУСТАЯ ВТОРАЯ СТРОКА");
  strcspn_test("", "abc", "ПУСТАЯ ПЕРВАЯ СТРОКА");
  strcspn_test("", "", "ОБЕ СТРОКИ ПУСТЫЕ");
  strcspn_test("Hello", "LL", "РАЗНЫЙ РЕГИСТР");
  strcspn_test("Hello", "lll", "ПОВТОРЯЮЩИЕСЯ СИМВОЛЫ В STR2");
  strcspn_test("Hello", "Hello", "ОДИНАКОВЫЕ СТРОКИ");
  strcspn_test("abc\0def", "d", "НУЛЕВОЙ СИМВОЛ ВНУТРИ STR1");
  strcspn_test("abc", "x\0b", "НУЛЕВОЙ СИМВОЛ ВНУТРИ STR2");
  strcspn_test("Hello world", " \t\n", "ПОИСК ПРОБЕЛЬНОГО СИМВОЛА");

  // strlen test
  num = strlen(str);
  num2 = s21_strlen(str);

  printf("\nSTRLEN ПРОВЕРКА:\n");
  printf("Оригинал: %zu\n", num);
  printf("Наша версия: %zu\n", num2);

  return 0;
}
