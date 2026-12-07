#!/bin/bash
# direct.sh : validation independent of the base/realisation reduction. All connected graphs on n = 7..10 vertices with
# excess <= 8 (e <= n+8), tested for 4C>=3-saturation straight from the definition by chk.exe (nu.h: nu(G+uv) >= 4 for
# every non-edge uv, nu(G) <= 3). Prediction of the reduction + search: none is saturated.
mkdir -p direct
for n in 7 8 9 10; do /d/research/conjecture2/tools/bin/geng -cq $n $((n-1)):$((n+8)) 2>/dev/null | ./chk.exe 4 | awk -v n=$n '{t++; if($0 ~ / sat=1 /){s++; print > "direct/sat_n" n ".txt"}} END{print "n=" n " graphs " t " saturated " s+0}' ; done > direct/summary.txt
