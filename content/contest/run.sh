INP="$1.inp"
NAME="${1##*/}"
BIN=".tmp/${NAME%.*}"

mkdir -p .tmp
clang++ -std=c++20 -g -O0 -Wall -Wextra "$1" -o "$BIN" &&
[[ -r "$INP" ]] && cat "$INP" | "$BIN" || "$BIN"