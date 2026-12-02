#include <errno.h>
#include <getopt.h>
#include <locale.h>
#include <regex.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool ignore_case;
  bool invert;
  bool count;
  bool files_with_matches;
  bool number;
  bool no_filename;
  bool silent;
  bool only_matching;
  bool pattern_given;
} Flags;

typedef struct Pattern {
  char* text;
  regex_t regex;
  bool compiled;
  struct Pattern* next;
} Pattern;

typedef struct {
  Pattern* head;
} Patterns;

typedef struct {
  size_t line_number;
  size_t match_count;
  bool print_filename;
  bool has_match;
  bool has_error;
} State;

bool add_pattern(const char* text, size_t length, Patterns* patterns) {
  Pattern* pattern = calloc(1, sizeof(*pattern));
  if (pattern != NULL) {
    pattern->text = malloc(length + 1);
  }
  bool status = pattern == NULL || pattern->text == NULL;
  if (status) {
    free(pattern);
    fprintf(stderr, "s21_grep: недостаточно памяти\n");
  } else {
    memcpy(pattern->text, text, length);
    pattern->text[length] = '\0';
    pattern->next = patterns->head;
    patterns->head = pattern;
  }
  return status;
}

void free_patterns(Patterns* patterns) {
  Pattern* pattern = patterns->head;
  while (pattern != NULL) {
    Pattern* next = pattern->next;
    if (pattern->compiled) {
      regfree(&pattern->regex);
    }
    free(pattern->text);
    free(pattern);
    pattern = next;
  }
  patterns->head = NULL;
}

bool add_patterns(const char* text, Patterns* patterns) {
  bool status = false;
  const char* end;
  do {
    end = strchr(text, '\n');
    size_t length = end == NULL ? strlen(text) : (size_t)(end - text);
    status = add_pattern(text, length, patterns);
    if (end != NULL) {
      text = end + 1;
    }
  } while (!status && end != NULL);
  return status;
}

bool grow_line(char** line, size_t* capacity) {
  bool status = *capacity > SIZE_MAX / 2;
  if (status) {
    errno = ENOMEM;
  } else {
    size_t new_capacity = *capacity == 0 ? 256 : *capacity * 2;
    char* buffer = realloc(*line, new_capacity);
    status = buffer == NULL;
    if (!status) {
      *line = buffer;
      *capacity = new_capacity;
    }
  }
  return status;
}

int read_line(FILE* file, char** line, size_t* capacity) {
  size_t length = 0;
  int ch;
  int status = 0;
  bool done = false;
  while (!done && status >= 0 && (ch = fgetc(file)) != EOF) {
    if (length + 1 >= *capacity && grow_line(line, capacity)) {
      status = -1;
    } else {
      status = 1;
      done = ch == '\n' || ch == '\0';
      if (!done) {
        (*line)[length++] = (char)ch;
      }
    }
  }
  if (status > 0) {
    (*line)[length] = '\0';
  }
  if (ferror(file) && errno == EISDIR) {
    status = 0;
  } else if (ferror(file)) {
    status = -1;
  }
  return status;
}

bool load_pattern_file(const char* filename, Patterns* patterns) {
  FILE* file = strcmp(filename, "-") == 0 ? stdin : fopen(filename, "r");
  bool status = file == NULL;
  if (status) {
    perror(filename);
  } else {
    char* line = NULL;
    size_t capacity = 0;
    int result = 0;
    while (!status && (result = read_line(file, &line, &capacity)) > 0) {
      status = add_pattern(line, strlen(line), patterns);
    }
    if (result < 0) {
      perror(filename);
      status = true;
    }
    free(line);
    if (file != stdin && fclose(file) != 0) {
      perror(filename);
      status = true;
    }
  }
  return status;
}

bool apply_flag(int opt, Flags* flags) {
  bool status = false;
  switch (opt) {
    case 'i':
      flags->ignore_case = true;
      break;
    case 'v':
      flags->invert = true;
      break;
    case 'c':
      flags->count = true;
      break;
    case 'l':
      flags->files_with_matches = true;
      break;
    case 'n':
      flags->number = true;
      break;
    case 'h':
      flags->no_filename = true;
      break;
    case 's':
      flags->silent = true;
      break;
    case 'o':
      flags->only_matching = true;
      break;
    default:
      fprintf(stderr, "s21_grep: неверный флаг или отсутствует аргумент\n");
      status = true;
      break;
  }
  return status;
}

bool set_flags(int argc, char* argv[], Flags* flags, Patterns* patterns,
               int* filename_indx) {
  char** pattern_files = calloc((size_t)argc, sizeof(*pattern_files));
  bool status = pattern_files == NULL;
  size_t file_count = 0;
  int opt;
  opterr = 0;
  if (status) {
    fprintf(stderr, "s21_grep: недостаточно памяти\n");
  }
  while (!status &&
         (opt = getopt_long(argc, argv, "e:ivclnhsf:o", NULL, NULL)) != -1) {
    if (opt == 'e') {
      flags->pattern_given = true;
      status = add_patterns(optarg, patterns);
    } else if (opt == 'f') {
      flags->pattern_given = true;
      pattern_files[file_count++] = optarg;
    } else {
      status = apply_flag(opt, flags);
    }
  }
  for (size_t i = 0; !status && i < file_count; i++) {
    status = load_pattern_file(pattern_files[i], patterns);
  }
  free(pattern_files);
  *filename_indx = optind;
  if (!status && !flags->pattern_given) {
    if (*filename_indx < argc) {
      status = add_patterns(argv[(*filename_indx)++], patterns);
    } else {
      fprintf(stderr, "s21_grep: не указан шаблон\n");
      status = true;
    }
  }
  return status;
}

bool compile_pattern(Pattern* pattern, const Flags* flags) {
  bool status = false;
  if (!pattern->compiled) {
    int result = regcomp(&pattern->regex, pattern->text,
                         flags->ignore_case ? REG_ICASE : 0);
    if (result != 0) {
      char message[256];
      regerror(result, &pattern->regex, message, sizeof(message));
      fprintf(stderr, "s21_grep: %s\n", message);
      status = true;
    } else {
      pattern->compiled = true;
    }
  }
  return status;
}

int find_match(const char* line, Patterns* patterns, const Flags* flags,
               Pattern** chosen, regmatch_t* match) {
  int status = 0;
  *chosen = NULL;
  for (Pattern* pattern = patterns->head; pattern != NULL && status == 0;
       pattern = pattern->next) {
    if (compile_pattern(pattern, flags)) {
      status = -1;
    } else {
      int result = regexec(&pattern->regex, line, 1, match, 0);
      if (result == 0) {
        *chosen = pattern;
        status = 1;
      } else if (result != REG_NOMATCH) {
        fprintf(stderr, "s21_grep: ошибка поиска\n");
        status = -1;
      }
    }
  }
  return status;
}

void print_prefix(const char* filename, const Flags* flags, const State* st) {
  if (st->print_filename) {
    printf("%s:", filename);
  }
  if (flags->number) {
    printf("%zu:", st->line_number);
  }
}

bool print_matches(const char* line, const char* filename, Pattern* pattern,
                   regmatch_t match, const Flags* flags, const State* st) {
  bool status = false;
  size_t offset = 0;
  bool done = false;
  while (!done && !status) {
    size_t start = offset + (size_t)match.rm_so;
    size_t end = offset + (size_t)match.rm_eo;
    if (start != end) {
      print_prefix(filename, flags, st);
      fwrite(line + start, 1, end - start, stdout);
      putchar('\n');
    }
    done = line[end] == '\0';
    if (!done) {
      offset = end + (start == end);
      int result =
          regexec(&pattern->regex, line + offset, 1, &match, REG_NOTBOL);
      done = result == REG_NOMATCH;
      if (result != 0 && result != REG_NOMATCH) {
        fprintf(stderr, "s21_grep: ошибка поиска\n");
        status = true;
      }
    }
  }
  return status;
}

void process_file(FILE* file, const char* filename, const Flags* flags,
                  Patterns* patterns, State* st) {
  char* line = NULL;
  size_t capacity = 0;
  int result = 0;
  bool done = false;
  st->line_number = 0;
  st->match_count = 0;
  while (!done && !st->has_error &&
         (result = read_line(file, &line, &capacity)) > 0) {
    st->line_number++;
    Pattern* chosen = NULL;
    regmatch_t match;
    int found = find_match(line, patterns, flags, &chosen, &match);
    if (found < 0) {
      st->has_error = true;
    } else if ((found != 0) != flags->invert) {
      st->match_count++;
      st->has_match = true;
      if (flags->files_with_matches) {
        puts(filename);
        done = true;
      } else if (!flags->count && !flags->only_matching) {
        print_prefix(filename, flags, st);
        puts(line);
      } else if (!flags->count && !flags->invert) {
        st->has_error = print_matches(line, filename, chosen, match, flags, st);
      }
    }
  }
  if (result < 0) {
    if (!flags->silent) {
      perror(filename);
    }
    st->has_error = true;
  }
  if (flags->count && (!flags->files_with_matches || st->match_count == 0)) {
    if (st->print_filename) {
      printf("%s:", filename);
    }
    printf("%zu\n", st->match_count);
  }
  free(line);
}

int process_with_flags(int argc, char* argv[], int filename_indx,
                       const Flags* flags, Patterns* patterns) {
  State st = {0};
  st.print_filename = argc - filename_indx > 1 && !flags->no_filename;
  int file_count = argc - filename_indx;
  if (file_count == 0) {
    process_file(stdin, "(standard input)", flags, patterns, &st);
  }
  for (int i = filename_indx; i < argc; i++) {
    bool use_stdin = strcmp(argv[i], "-") == 0;
    const char* filename = use_stdin ? "(standard input)" : argv[i];
    FILE* file = use_stdin ? stdin : fopen(filename, "r");
    if (file == NULL) {
      if (!flags->silent) {
        perror(filename);
      }
      st.has_error = true;
    } else {
      bool previous_error = st.has_error;
      st.has_error = false;
      process_file(file, filename, flags, patterns, &st);
      st.has_error = st.has_error || previous_error;
      if (!use_stdin && fclose(file) != 0) {
        if (!flags->silent) {
          perror(filename);
        }
        st.has_error = true;
      }
    }
  }
  if (fflush(stdout) == EOF || ferror(stdout)) {
    fprintf(stderr, "s21_grep: ошибка записи\n");
    st.has_error = true;
  }
  return st.has_error ? 2 : !st.has_match;
}

int main(int argc, char* argv[]) {
  setlocale(LC_ALL, "");
  Flags flags = {0};
  Patterns patterns = {0};
  int filename_indx = 0;
  int status = 2;
  if (!set_flags(argc, argv, &flags, &patterns, &filename_indx)) {
    status = process_with_flags(argc, argv, filename_indx, &flags, &patterns);
  }
  free_patterns(&patterns);
  return status;
}
