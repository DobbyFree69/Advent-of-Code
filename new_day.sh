#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <year> <day>"
    echo "Example: $0 2026 1"
    exit 1
fi

YEAR="$1"
DAY_NUM="$2"

if ! [[ "$DAY_NUM" =~ ^[0-9]+$ ]]; then
    echo "Error: day must be a positive integer (e.g., 1 or 01)." >&2
    exit 1
fi

DAY_UNPADDED="$((10#$DAY_NUM))"
DAY_PADDED=$(printf "%02d" "$DAY_UNPADDED")

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DAY_DIR="${SCRIPT_DIR}/${YEAR}/Day_${DAY_PADDED}"
CPP_FILE="${DAY_DIR}/Day_${DAY_PADDED}.cpp"
INPUT_FILE="${DAY_DIR}/input.txt"
TEMPLATE_FILE="${SCRIPT_DIR}/Templates/DayTemplate.cpp"

# Load AOC_SESSION from .aoc_session or .env if not already in the environment
if [ -z "${AOC_SESSION:-}" ] && [ -f "${SCRIPT_DIR}/.aoc_session" ]; then
    AOC_SESSION="$(tr -d '[:space:]' < "${SCRIPT_DIR}/.aoc_session")"
fi

if [ -z "${AOC_SESSION:-}" ] && [ -f "${SCRIPT_DIR}/.env" ]; then
    ENV_VAL="$(grep -E '^AOC_SESSION=' "${SCRIPT_DIR}/.env" | head -n 1 | cut -d '=' -f2- || true)"
    ENV_VAL="${ENV_VAL%\"}"
    ENV_VAL="${ENV_VAL#\"}"
    ENV_VAL="${ENV_VAL%\'}"
    ENV_VAL="${ENV_VAL#\'}"
    AOC_SESSION="$(printf '%s' "$ENV_VAL" | tr -d '[:space:]')"
fi

AOC_SESSION="${AOC_SESSION#session=}"

mkdir -p "$DAY_DIR"

if [ -e "$CPP_FILE" ]; then
    echo "Skipped $(basename "$CPP_FILE") (already exists)"
elif [ -f "$TEMPLATE_FILE" ]; then
    sed \
        -e "s/{{YEAR}}/${YEAR}/g" \
        -e "s/{{DAY}}/${DAY_PADDED}/g" \
        -e "s/{{DAY_UNPADDED}}/${DAY_UNPADDED}/g" \
        "$TEMPLATE_FILE" > "$CPP_FILE"
    echo "Created $(basename "$CPP_FILE") from $(basename "$TEMPLATE_FILE")"
else
    cat <<'EOF' > "$CPP_FILE"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "utils_grid.h"

int main() {
    std::ifstream f("input.txt");
    if (!f) {
        std::cout << "Problem med fil " << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(f, line)) {
        if (line.empty()) {
            continue;
        }
        // Parse input
    }

    f.close();
    return 0;
}
EOF
    echo "Created $(basename "$CPP_FILE") using built-in default (no $TEMPLATE_FILE found)"
fi

if [ -s "$INPUT_FILE" ]; then
    echo "Skipped $(basename "$INPUT_FILE") (already exists and is non-empty)"
    exit 0
fi

if [ -n "${AOC_SESSION:-}" ]; then
    URL="https://adventofcode.com/${YEAR}/day/${DAY_UNPADDED}/input"
    TMP_INPUT="$(mktemp)"
    trap 'rm -f "$TMP_INPUT"' EXIT

    if curl -fsSL \
        -b "session=${AOC_SESSION}" \
        -A "github.com/advent-of-code-cpp-template via curl (new_day.sh)" \
        "$URL" -o "$TMP_INPUT" && [ -s "$TMP_INPUT" ]; then
        mv "$TMP_INPUT" "$INPUT_FILE"
        echo "Fetched $(basename "$INPUT_FILE") from AoC"
    else
        rm -f "$TMP_INPUT"
        touch "$INPUT_FILE"
        echo "Warning: fetch failed for $(basename "$INPUT_FILE"); check AOC_SESSION or puzzle unlock time" >&2
    fi
else
    touch "$INPUT_FILE"
    echo "Created empty $(basename "$INPUT_FILE") (set AOC_SESSION or .aoc_session to auto-fetch)"
fi