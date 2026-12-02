#!/bin/sh

mode=${1:-busybox}
case "$mode" in
  busybox)
    command -v busybox >/dev/null || {
      printf 'Для проверки BusyBox нужен установленный busybox.\n' >&2
      exit 2
    }
    target=s21_grep
    ;;
  gnu)
    case "$(grep --version 2>/dev/null)" in
      *'GNU grep'*) ;;
      *) printf 'Для этой проверки нужен GNU grep в PATH.\n' >&2; exit 2 ;;
    esac
    target=s21_grep_GNU
    ;;
  *) printf 'Usage: %s busybox|gnu [binary]\n' "$0" >&2; exit 2 ;;
esac

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd) || exit 2
if [ "$#" -ge 2 ]; then
  binary=$2
else
  binary="$script_dir/$target"
  "${CC:-gcc}" -Wall -Wextra -Werror -std=c11 \
    "$script_dir/$target.c" -o "$binary" || exit 2
fi
binary_dir=$(CDPATH= cd -- "$(dirname -- "$binary")" && pwd) || exit 2
binary="$binary_dir/$(basename -- "$binary")"
[ -x "$binary" ] || exit 2
scratch=$(mktemp -d) || exit 2
trap 'rm -rf -- "$scratch"' EXIT
trap 'exit 2' HUP INT TERM
cd -- "$scratch" || exit 2
LC_ALL=C
export LC_ALL
unset GREP_OPTIONS POSIXLY_CORRECT
passed=0
failed=0

reference() {
  if [ "$mode" = busybox ]; then
    busybox grep "$@"
  else
    grep "$@"
  fi
}

check() {
  reference "$@" <test.stdin >expected.out 2>expected.err
  expected_status=$?
  "$binary" "$@" <test.stdin >actual.out 2>actual.err
  actual_status=$?
  expected_error=0
  actual_error=0
  [ -s expected.err ] && expected_error=1
  [ -s actual.err ] && actual_error=1
  if [ "$expected_status" -eq "$actual_status" ] &&
     [ "$expected_error" -eq "$actual_error" ] &&
     cmp -s expected.out actual.out; then
    passed=$((passed + 1))
  else
    failed=$((failed + 1))
    printf 'FAIL:'
    printf ' <%s>' "$@"
    printf ' (status %s/%s, stderr %s/%s)\n' \
      "$expected_status" "$actual_status" "$expected_error" "$actual_error"
    diff -u expected.out actual.out
  fi
}

printf 'alpha beta alpha\nALPHA\n\nbeta42\n123\nomega\nlast alpha' >first.txt
: >test.stdin
printf 'nothing\nbeta alpha\naaa\n-flag\n' >second.txt
printf 'alpha\nbeta\n' >patterns.txt
printf 'a.*a\n^beta\n' >other_patterns.txt
printf '\n' >blank_pattern.txt
: >empty.txt
: >empty_patterns.txt
printf 'alpha\r\nALPHA\r\nbeta\r\n' >crlf.txt
printf 'alpha\n' >'space name.txt'
printf 'alpha\n' > ./-file

# Все сочетания восьми логических флагов с обычным шаблоном, -e и -f.
mask=0
while [ "$mask" -lt 256 ]; do
  flags='-'
  bit=1
  for flag in i v c l n h s o; do
    if [ $((mask & bit)) -ne 0 ]; then flags="$flags$flag"; fi
    bit=$((bit * 2))
  done
  if [ "$flags" = '-' ]; then
    set --
  else
    set -- "$flags"
  fi
  check "$@" alpha first.txt second.txt
  check "$@" -e alpha -e beta first.txt second.txt
  check "$@" -f patterns.txt first.txt second.txt
  mask=$((mask + 1))
done

for pattern in '' '^' '$' 'a*' 'b*' '[0-9][0-9]*' '^alpha' \
               'alpha$' 'a.*a' 'a\{2\}' '\(alpha\)' '[[:upper:]]' 'absent'; do
  check "$pattern" first.txt second.txt
  check -n "$pattern" first.txt
  check -o "$pattern" first.txt second.txt
  check -ino "$pattern" first.txt second.txt
  check -vo "$pattern" first.txt second.txt
  check -co "$pattern" first.txt second.txt
done

for file in patterns.txt other_patterns.txt blank_pattern.txt empty_patterns.txt; do
  check -f "$file" first.txt second.txt
  check -nof "$file" first.txt second.txt
  check -vf "$file" first.txt second.txt
  check -e alpha -f "$file" first.txt second.txt
  check -o -f "$file" -f patterns.txt first.txt second.txt
done

multiline=$(printf 'alpha\nbeta')
trailing=$(printf 'alpha\nX')
trailing=${trailing%X}
check -no -e "$multiline" first.txt second.txt
check -o -e "$trailing" first.txt second.txt
check -o -e alpha -e 'alpha beta' first.txt
check -o -e 'alpha beta' -e alpha first.txt
check -o -e beta -e alpha first.txt
check -o -e '' -e alpha first.txt
check -o -e '^' -e beta first.txt
check -cl alpha first.txt empty.txt
check -cl absent first.txt second.txt
check -cl -v alpha empty.txt second.txt
check -n alpha 'space name.txt'
check -e -flag second.txt
check -- alpha ./-file
check -ealpha first.txt
check -fpatterns.txt first.txt
check alpha first.txt -n
check -in alpha crlf.txt
check alpha empty.txt
check -c alpha empty.txt
check -l alpha empty.txt
check alpha missing.txt first.txt
check -s alpha missing.txt first.txt
check alpha . first.txt
check -c alpha .
check -s alpha .
check -c alpha missing.txt empty.txt
check -s -f missing_patterns.txt first.txt
check '[' first.txt
check '[' empty.txt
check -e alpha -e '[' first.txt
check --s21-invalid-option alpha first.txt
check -e
check -f
check
cp first.txt test.stdin
check -n alpha
check -n alpha - second.txt
cp patterns.txt test.stdin
check -f - first.txt
: >test.stdin

awk 'BEGIN { for (i = 0; i < 10000; i++) printf "x"; printf "alpha\n"; }' >long.txt
check -n alpha long.txt
check -o alpha long.txt

if [ "$mode" = busybox ]; then
  printf 'alpha\000beta\n\000alpha' >nul.txt
  check -n alpha nul.txt
  check -ov beta nul.txt
  check -c '' nul.txt
fi

printf '%s: %s passed, %s failed\n' "$mode" "$passed" "$failed"
[ "$failed" -eq 0 ]

