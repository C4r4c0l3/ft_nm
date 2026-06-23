#!/usr/bin/env bash
# check_nm_combinations.sh – compare your nm implementation against the system one
# Usage: ./check_nm_combinations.sh /path/to/my_nm /path/to/executable

set -euo pipefail

if [[ $# -ne 2 ]]; then
  echo "Usage: $0 /path/to/my_nm /path/to/executable" >&2
  exit 1
fi

MY_NM=$1
TARGET=$2
OG_NM=$(command -v nm)

FLAGS=(-g -a -r -p -u)

# Colours
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

LOGFILE="nm_diff_$(basename "$TARGET")_$(date +%Y%m%d_%H%M%S).log"
: > "$LOGFILE"

echo "Comparing $MY_NM ↔ $OG_NM" | tee -a "$LOGFILE"
echo "Target: $TARGET" | tee -a "$LOGFILE"
echo "Log file: $LOGFILE"
echo

# Generate all combinations (power set)
n=${#FLAGS[@]}
for ((i=0; i<(1<<n); i++)); do
  combo=()
  for ((j=0; j<n; j++)); do
    if (( (i>>j)&1 )); then
      combo+=("${FLAGS[j]}")
    fi
  done

  # Label to display
  if [ ${#combo[@]} -eq 0 ]; then
    flag_label="(no flags)"
  else
    flag_label="${combo[*]}"
  fi

  og_out=$(mktemp)
  my_out=$(mktemp)

  # Run both nm commands
  "$OG_NM" "${combo[@]}" "$TARGET" >"$og_out" 2>&1
  "$MY_NM" "${combo[@]}" "$TARGET" >"$my_out" 2>&1

  # Compare outputs
  if diff -u "$og_out" "$my_out" >/dev/null; then
    printf "%-30s ${GREEN}OK${NC}\n" "$flag_label"
  else
    printf "%-30s ${RED}KO${NC}\n" "$flag_label"

    {
      echo
      echo "===== mismatch for $flag_label ====="
      diff -u "$og_out" "$my_out"
    } | tee -a "$LOGFILE"
  fi

  rm -f "$og_out" "$my_out"
done

echo
echo "Finished. Detailed mismatches (if any) are in $LOGFILE"

