#!/usr/bin/env bash
set -euo pipefail

exe=${1:-./build/common_centroid_placement}
cells=${2:-25000000}

printf '#OUTPUT_FORMAT=CSV\n#INCLUDE_DETAILS=false\n#CASE=1\n#ROWS=1\n#DEVICES\nA,Unit,NMOS,%s,1,1,1\n#DUMMIES\n.,Spacer,Guard\n' "$cells" |
  /usr/bin/time -f 'elapsed=%e s peak_rss=%M KiB' "$exe" >/dev/null
