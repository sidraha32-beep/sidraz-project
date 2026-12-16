#!/usr/bin/env bash
set -e
command -v gcc >/dev/null 2>&1 || { echo "gcc is required"; exit 1; }
gcc -std=c11 -Wall -Wextra -Werror grade.c -o grade_test -lm
printf '2\nMicroeconomics\n85\n7.5\nInternational Business\n92\n7.5\nn\n' | ./grade_test
rm -f grade_test
echo "C compile/run check passed."
