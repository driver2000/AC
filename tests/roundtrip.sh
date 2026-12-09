#!/bin/sh
# Round-trip and corruption checks. Usage: tests/roundtrip.sh [path/to/ac]
# Build first, e.g.: g++ -std=c++17 -O2 -Wall -o ac main.cpp Encoder.cpp Decoder.cpp
AC=$(cd "$(dirname "${1:-./ac}")" && pwd)/$(basename "${1:-./ac}")
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; cd "$T" || exit 1
fail=0
ok()  { echo "PASS $1"; }
bad() { echo "FAIL $1"; fail=1; }

printf 'cbbcicbbccicbbbccbbiibcccciccb' > text
printf 'hello\nworld\n' > newline
printf '\377\n\377\n\377\377\n' > bytes
head -c 40000 /dev/zero | tr '\0' a > many_a
(head -c 300 /dev/zero | tr '\0' a; printf b) > skewed
head -c 600 /dev/urandom | od -An -v -tu1 | tr -cd '0-9 ' | tr '0-9' 'ab' | head -c 600 > two_symbol_600
head -c 100000 /dev/urandom > random
: > empty
printf x > abc   # name ends in 'c'

for f in text newline bytes many_a skewed two_symbol_600 random empty abc; do
  if "$AC" $f $f.ac >/dev/null 2>&1 && "$AC" -d $f.ac $f.out >/dev/null 2>&1 && cmp -s $f $f.out
  then ok "roundtrip $f"; else bad "roundtrip $f"; fi
done

# corrupted inputs must be rejected (non-zero exit)
reject() { if "$AC" -d "$2" out >/dev/null 2>&1; then bad "reject $1"; else ok "reject $1"; fi; }
n=$(wc -c < skewed.ac)
head -c $((n-1)) skewed.ac > c; reject "truncated stream" c
(cat skewed.ac; printf x) > c;  reject "trailing byte" c
cp skewed.ac c; printf '\125' | dd of=c bs=1 seek=$((n-2)) conv=notrunc 2>/dev/null; reject "corrupted stream byte" c
cp skewed.ac c; printf '\125' | dd of=c bs=1 seek=6 conv=notrunc 2>/dev/null;        reject "corrupted header byte" c
head -c 10 skewed.ac > c;       reject "truncated header" c
: > c;                          reject "empty file" c
exit $fail
