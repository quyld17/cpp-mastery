#!/usr/bin/env bash
# Build & chạy 1 file bài tập.
#   ./run.sh path/to/file.cpp           # debug: -O0 -g + AddressSanitizer + UBSan (mặc định, dùng khi học)
#   ./run.sh -O path/to/file.cpp        # release: -O2 (dùng cho benchmark)
#   ./run.sh -T path/to/file.cpp        # ThreadSanitizer (dùng cho bài multithread)
#   CXX=g++-14 ./run.sh file.cpp        # đổi compiler
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
MODE=debug
case "${1:-}" in
  -O) MODE=release; shift ;;
  -T) MODE=tsan; shift ;;
esac
if [[ $# -lt 1 ]]; then
  echo "usage: $0 [-O|-T] file.cpp [args...]"; exit 1
fi
SRC="$1"; shift
OUT="$ROOT/build/$(basename "${SRC%.*}")_$MODE"
mkdir -p "$ROOT/build"
CXX="${CXX:-clang++}"
FLAGS=(-std=c++20 -Wall -Wextra -Wshadow -Wno-unused-parameter -I"$ROOT/include")
case $MODE in
  debug)   FLAGS+=(-g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer) ;;
  release) FLAGS+=(-O2 -DNDEBUG) ;;
  tsan)    FLAGS+=(-g -O1 -fsanitize=thread) ;;
esac
"$CXX" "${FLAGS[@]}" "$SRC" -o "$OUT" -pthread
"$OUT" "$@"
