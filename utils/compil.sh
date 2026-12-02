#!/usr/bin/env bash
# Usage : ./utils/compil.sh day1
# Compile chaque .cpp du dossier dayX en un exécutable du même nom,
# en y liant utils/utils.cpp s'il existe.

set -e

if [ $# -ne 1 ] || [ ! -d "$1" ]; then
    echo "Usage : $0 <dossier dayX>" >&2
    exit 1
fi

DAY_DIR="${1%/}"
UTILS_DIR="$(cd "$(dirname "$0")" && pwd)"
FLAGS="-std=c++20 -O2 -Wall -Wextra -I$UTILS_DIR"

UTILS_SRC=""
[ -f "$UTILS_DIR/utils.cpp" ] && UTILS_SRC="$UTILS_DIR/utils.cpp"

shopt -s nullglob
sources=("$DAY_DIR"/*.cpp)
if [ ${#sources[@]} -eq 0 ]; then
    echo "Aucun .cpp dans $DAY_DIR" >&2
    exit 1
fi

for src in "${sources[@]}"; do
    exe="${src%.cpp}"
    echo "Compilation : $src -> $exe"
    g++ $FLAGS "$src" $UTILS_SRC -o "$exe"
done

echo "OK"
