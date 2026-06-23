#!/usr/bin/env bash
# build-dups-32.sh  -- generate lots of identical symbols and list them with nm, 32‑bit build
# Usage: ./build-dups-32.sh [COUNT]      (COUNT = how many duplicates; default 100)

set -euo pipefail

COUNT=${1:-100}                 # number of duplicate() copies to generate
WORKDIR=dup-nm-demo-32          # build directory
CC="gcc -m32"                   # 32‑bit compile + link

# ---------------------------------------------------------------------------
# Sanity check: can we compile a dummy 32‑bit file?
# ---------------------------------------------------------------------------
echo 'int main(){}' | $CC -x c - -o /dev/null 2>/dev/null || {
  echo "ERROR: $CC failed. Install 32‑bit glibc/dev packages (gcc‑multilib, libc6‑dev:i386, …)." >&2
  exit 1
}

echo ">>> Generating $COUNT translation units in ./$WORKDIR …"
mkdir -p "$WORKDIR"
cd "$WORKDIR"

# ---------------------------------------------------------------------------
# 1. Generate mod1.c … modN.c with static duplicate()
# ---------------------------------------------------------------------------
for i in $(seq 1 "$COUNT"); do
  cat > "mod$i.c" <<EOF
/* translation unit $i */
static int duplicate(void) { return $i; }
int call$i(void)            { return duplicate(); }
EOF
done

# ---------------------------------------------------------------------------
# 2. Minimal main.c so the linker is satisfied
# ---------------------------------------------------------------------------
cat > main.c <<'EOF'
int call1(void);
int main(void)
{
    return call1();
}
EOF

# ---------------------------------------------------------------------------
# 3. Build objects and link 32‑bit executable
# ---------------------------------------------------------------------------
echo ">>> Compiling $COUNT objects + main.c (32‑bit) …"
$CC -g -O0 -c mod*.c main.c

echo ">>> Linking 32‑bit executable ./demo32 …"
$CC -g -O0 -o demo32 main.o mod*.o

# ---------------------------------------------------------------------------
# 4. List duplicate symbols
# ---------------------------------------------------------------------------
echo ">>> nm output (one line per duplicate):"
nm -A demo32 | grep ' duplicate$'

echo ">>> Total duplicates found: $(nm -A demo32 | grep -c ' duplicate$')"
echo "All done – run ./demo32 if you like (it just exits)."

