# School 21 Projects

A collection of my C programming projects for the School 21 curriculum.

## SimpleBashUtils

| Project | GNU variant | BusyBox variant |
| --- | --- | --- |
| [cat](./SimpleBashUtils/cat/) | `s21_cat_GNU` | `s21_cat_busybox` |
| [grep](./SimpleBashUtils/grep/) | `s21_grep_GNU` | `s21_grep` |

`cat` reads multiple files and supports line numbering (`-n`, `-b`), squeezing
repeated blank lines (`-s`), and displaying line endings, tabs, and non-printing
characters. Both builds accept combined short options such as `-e`, `-t`, and
`-A`, and long options such as `--number`.

`grep` searches files or standard input using basic regular expressions. Both
variants accept patterns via `-e` and `-f` and support `-i`, `-v`, `-c`, `-l`,
`-n`, `-h`, `-s`, and `-o`.

### Build and test

On Linux, build both variants of each utility with GCC and GNU Make.

```sh
make -C SimpleBashUtils/cat
make -C SimpleBashUtils/grep
```

The test scripts compare the builds with GNU `cat` and `grep` or with the
corresponding BusyBox applet. Running both suites requires Bash, GNU coreutils,
GNU grep, and BusyBox with the `cat` and `grep` applets available in `PATH`.

```sh
make -C SimpleBashUtils/cat -k test TEST_MODE=quick
make -C SimpleBashUtils/grep -k test
```

Omit `TEST_MODE=quick` to run the full `cat` suite. Use `test-gnu` or
`test-busybox` in either directory to test one variant at a time.

## StringPlus

[StringPlus](./S21_StringPlus/stringplus/) is a work in progress. It contains
implementations of `s21_strlen`, `s21_strncpy`, and `s21_strcspn`, the shared
header, and a small comparison program (`testing_output.c`). A library build
and automated test suite are still pending.

## About

These projects are part of my programming education at School 21. My focus is
on writing clear, maintainable code, understanding how programs work internally,
and improving my problem-solving skills.
