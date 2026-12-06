# Copy of the template with a check of the queue invariant at the top of the main loop
# and after it: five_color_inv(...) calls INVARIANT(), defined by the test.
src=$1/2_Graph/Planar_Five_Coloring.cpp
sed -e 's/five_color(/five_color_inv(/' \
  -e 's|^  for (int stamp = 0; q.size(); ) {$|&\n    INVARIANT();|' \
  -e 's|^  if ((int)ord.size() < n) return {};$|  INVARIANT();\n&|' "$src" > "$2/five_color_inv.h"
[ $(grep -c 'INVARIANT();' "$2/five_color_inv.h") = 2 ] || exit 1
