#!/bin/bash
# Independent excess-8 check: all bases with c = 8 and |V(R(B))| <= 15 (n_B = 1..15).
G=/d/research/conjecture2/tools/bin/geng; cd /d/research/conjecture3/hunt4b_sweep/leads/satkc/indep; mkdir -p runs8
r() { $G -cq $1 | MAXR=15 CMIN=8 ./satcheck2 8 > runs8/$2.out 2> runs8/$2.err; }
r "1 0:0" n1
for n in 2 3 4 5 6 7 8 9 10 11 12 13 14 15; do lo=$((n-1)); [ $((2*n-7)) -gt $lo ] && lo=$((2*n-7)); D=$((19-n)); [ $D -gt $((n-1)) ] && D=$((n-1)); [ $D -lt 2 ] && D=2; r "-d1 -D$D $n $lo:$((n+8))" n$n; done
echo done > runs8/all.done
