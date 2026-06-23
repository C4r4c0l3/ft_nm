#!/usr/bin/env bash
# build-dups.sh  -- generate lots of identical symbols and list them with nm
# Usage: ./build-dups.sh [COUNT]         (COUNT = how many duplicates; default 100)

set -euo pipefail

COUNT=${1:-100}                  # how many duplicate() copies you want
WORKDIR=dup-nm-demo              # everything lives here

echo ">>> Generating $COUNT translation units in ./$WORKDIR …"
mkdir -p "$WORKDIR"
cd "$WORKDIR"

# ---------------------------------------------------------------------------
# 1. Generate mod1.c … modN.c, each with its own static duplicate()
# ---------------------------------------------------------------------------
for i in $(seq 1 "$COUNT"); do
  cat > "mod$i.c" <<EOF
/* translation unit $i */
static int duplicate(void) { return $i; }
int call$i(void)            { return duplicate(); }
EOF
done

for j in $(seq 1 "$COUNT"); do
 cat > "_mod$i.c" <<EOF
/* translation unit $j */
static int _duplicate(void) { return $j; }
int _call$j(void)            { return _duplicate(); }
EOF
done

# ---------------------------------------------------------------------------
# 2. Add a tiny main.c so the linker finds a global 'main'
# ---------------------------------------------------------------------------
cat > main.c <<'EOF'
/* minimal stub just to satisfy the C runtime */
int call1(void);
int main(void)
{
    return call1();   /* arbitrary; we only care that 'main' exists */
}
EOF

# ---------------------------------------------------------------------------
# 3.  Build:  compile objects + link executable  (no optimisations so symbols stay)
# ---------------------------------------------------------------------------
echo ">>> Compiling $COUNT objects + main.c …"
gcc -g -O0 -c  _mod*.c mod*.c main.c
echo ">>> Linking executable ./demo …"
gcc -g -O0 -o demo main.o mod*.o _mod*.o

# ---------------------------------------------------------------------------
# 4.  Show how many duplicate symbols exist
# ---------------------------------------------------------------------------
echo ">>> nm output (one line per duplicate):"
nm -A demo | grep ' duplicate$'

echo ">>> Total duplicates found: $(nm -A demo | grep -c ' duplicate$')"
echo "All done – run ./demo if you like (it just exits)."

