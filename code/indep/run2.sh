#!/bin/bash
# Independent finite check: all bases with excess c <= 7 (n_B <= 14), via geng + satcheck2.
G=/d/research/conjecture2/tools/bin/geng; cd /d/research/conjecture3/hunt4b_sweep/leads/satkc/indep
r() { $G -cq $1 | ./satcheck2 7 > runs/$2.out 2> runs/$2.err; }
case $1 in
 X) r "1 0:0" n1; for n in 2 3 4 5 6 7 8 9 10 11 14; do lo=$((n>1?n-1:0)); r "-d1 -D$((n>2?17-n:2)) $n $lo:$((n+7))" n$n; done
    r "-d1 -D5 12 11:19 0/2" n12_0; r "-d1 -D4 13 12:20 0/2" n13_0 ;;
 Y) r "-d1 -D5 12 11:19 1/2" n12_1; r "-d1 -D4 13 12:20 1/2" n13_1 ;;
esac
echo done > runs/$1.done
