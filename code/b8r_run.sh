#!/bin/bash
# Excess-8 bases with minimal realisation <= 15 vertices, n_B = 13..15 (n_B <= 12 done in b8/). Split by number of extras kk.
G=/d/research/conjecture2/tools/bin/geng; D=/d/research/conjecture3/hunt4b_sweep/leads/satkc
p() { $G -cq $1 | FREEONLY=1 $D/free16 3 | CMIN=8 MAXR=15 $D/basechk8 8 x > b8r/$2.out 2> b8r/$2.err; }
cd $D
for j in "$@"; do case $j in
 A) p "-d3 -D4 15 23:23" n15k0; p "-d3 -D5 14 22:22" n14k0; p "-d2 -D5 14 21:21" n14k1; p "-d3 -D6 13 21:21" n13k0; p "-d1 -D6 13 19:19" n13k2 ;;
 B) p "-d1 -D6 13 20:20 0/3" n13k1_0 ;;
 C) p "-d1 -D6 13 20:20 1/3" n13k1_1 ;;
 D) p "-d1 -D6 13 20:20 2/3" n13k1_2 ;;
esac; echo done > b8r/$j.done; done
