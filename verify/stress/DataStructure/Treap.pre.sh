#!/usr/bin/env bash
# Treap's interval() has a "// operate" placeholder: hook it so the test can see the
# cut-out range; rename its rng (stress.h has one).
set -e
CB=$1; OUT=$2
grep -q '// operate' "$CB/3_Data_Structure/Treap.cpp"
sed -e 's|// operate|OPERATE(b);|' -e 's/\brng\b/treap_rng/g' "$CB/3_Data_Structure/Treap.cpp" > "$OUT/treap_hooked.h"
