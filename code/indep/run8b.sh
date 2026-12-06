#!/bin/bash
# Independent excess-8 check for n_B = 13..15 (|R| <= 15), with the degree prefilter; one geng call per edge count.
G=/d/research/conjecture2/tools/bin/geng; cd /d/research/conjecture3/hunt4b_sweep/leads/satkc/indep; mkdir -p runs8
r() { $G -cq $1 | ../degf $3 2>/dev/null | MAXR=15 CMIN=8 ./satcheck2 8 > runs8/$2.out 2> runs8/$2.err; }
r "-d3 -D4 15 23:23" b15e23 0; r "-d3 -D5 14 22:22" b14e22 0; r "-d2 -D5 14 21:21" b14e21 1
r "-d3 -D6 13 21:21" b13e21 0; r "-d1 -D6 13 19:19" b13e19 2; r "-d1 -D6 13 20:20" b13e20 1
echo done > runs8/b.done
