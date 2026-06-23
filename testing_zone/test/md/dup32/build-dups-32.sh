#!/usr/bin/env bash
# build-dups-32.sh  -- build many identical symbols into a 32‑bit exe
# Usage inside Docker:  ./build-dups-32.sh [COUNT]

set -euo pipefail
COUNT=${1:-100}
WORKDIR=dup-nm-demo-32
CC="gcc -m32"

# quick sanity check
echo 'int main(){}' | $CC -x c - -o /dev/null 2>/dev/null || {
  echo "ERROR: 32‑bit toolchain missing." >&2
  exit 1
}

mkdir -p "$WORKDIR"; cd "$WORKDIR"

# 1. generate mod*.c files
for i in $(seq 1 "$COUNT"); do
cat > "mod$i.c" <<EOF
static int duplicate(void) { return $i; }
int call$i(void)            { return duplicate(); }
EOF
done

# 2. stub main
cat > main.c <<'EOF'
int call1(void);
int main(void){ return call1(); }
EOF

# 3. compile & link
$CC -g -O0 -c mod*.c main.c
$CC -g -O0 -o demo32 main.o mod*.o

# 4. show duplicates (optional)
echo "built demo32 with $(nm -A demo32 | grep -c ' duplicate$') duplicate symbols"

