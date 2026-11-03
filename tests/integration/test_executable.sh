#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# paths relative to this script's location
ROOT_DIR="$SCRIPT_DIR/../.."
EXEC="$ROOT_DIR/hf_mp2_trexio_reader"
DATA_DIR="$SCRIPT_DIR/../data"
REF_DIR="$SCRIPT_DIR/../reference"
TOLERANCE="0.000001"

# colors only if output is a terminal
if [ -t 1 ]; then
    GREEN=$'\033[32m'; RED=$'\033[31m'; YELLOW=$'\033[33m'; RESET=$'\033[0m'
else
    GREEN=""; RED=""; YELLOW=""; RESET=""
fi

echo "==========================================================================="
echo " Running MP2 Integration tests   (tolerance = $TOLERANCE Eh)"
echo "==========================================================================="

if [ ! -f "$EXEC" ]; then
    echo "Error: Executable not found at $EXEC. compile it first."
    exit 1
fi

printf "%-12s %14s %18s %12s   %s\n" "Test" "expected" "Calculated" "|Diff|" "status"
echo "-----------------------------------------------------------------------------"

n_pass=0; n_fail=0; n_warn=0

# CLI checks: missing argument and non-existent file
"$EXEC" >/dev/null 2>&1
if [ $? -ne 0 ]; then
    printf "%-12s %14s %18s %12s   %s\n" "CLI:no-arg" "exit!=0" "exit!=0" "-" "${GREEN}PASS${RESET}"
    n_pass=$((n_pass + 1))
else
    printf "%-12s %14s %18s %12s   %s\n" "CLI:no-arg" "exit!=0" "exit==0" "-" "${RED}FAIL${RESET}"
    n_fail=$((n_fail + 1))
fi

"$EXEC" "non_existent_file.h5" >/dev/null 2>&1
if [ $? -ne 0 ]; then
    printf "%-12s %14s %18s %12s   %s\n" "CLI:bad-file" "exit!=0" "exit!=0" "-" "${GREEN}PASS${RESET}"
    n_pass=$((n_pass + 1))
else
    printf "%-12s %14s %18s %12s   %s\n" "CLI:bad-file" "exit!=0" "exit==0" "-" "${RED}FAIL${RESET}"
    n_fail=$((n_fail + 1))
fi

for file in "$DATA_DIR"/*.h5; do
    base_name=$(basename "$file" .h5)
    ref_file="$REF_DIR/${base_name}.expected"

    output=$("$EXEC" "$file" 2>/dev/null)
    exit_code=$?

    if [ $exit_code -ne 0 ]; then
        printf "%-12s %14s %18s %12s   %s\n" "$base_name" "-" "-" "-" "${RED}FAIL (crashed)${RESET}"
        n_fail=$((n_fail + 1))
        continue
    fi

    calculated=$(echo "$output" | grep "TOTAL MP2 ENERGY" | awk '{print $5}')

    if [ -z "$calculated" ]; then
        printf "%-12s %14s %18s %12s   %s\n" "$base_name" "-" "-" "-" "${RED}FAIL (parse error)${RESET}"
        n_fail=$((n_fail + 1))
        continue
    fi

    if [ ! -f "$ref_file" ]; then
        printf "%-12s %14s %18s %12s   %s\n" "$base_name" "-" "$calculated" "-" "${YELLOW}WARN (no reference)${RESET}"
        n_warn=$((n_warn + 1))
        continue
    fi

    expected=$(cat "$ref_file")

    # awk prints: <abs diff> <1 if pass else 0>
    read -r diff is_pass < <(awk -v calc="$calculated" -v ref="$expected" -v tol="$TOLERANCE" 'BEGIN {
        d = calc - ref;
        if (d < 0) d = -d;
        printf "%.2e %d\n", d, (d < tol) ? 1 : 0;
    }')

    if [ "$is_pass" -eq 1 ]; then
        status="${GREEN}PASS${RESET}"
        n_pass=$((n_pass + 1))
    else
        status="${RED}FAIL${RESET}"
        n_fail=$((n_fail + 1))
    fi

    printf "%-12s %14s %18s %12s   %s\n" "$base_name" "$expected" "$calculated" "$diff" "$status"
done

echo "============================================================================="
echo " Summary: $n_pass passed, $n_fail failed, $n_warn with no reference"
echo "============================================================================="

[ "$n_fail" -eq 0 ] || exit 1
