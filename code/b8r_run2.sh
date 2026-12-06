#!/bin/bash
# Same as run.sh, with the degree prefilter degf in front (remaining cases of the excess-8 search).
G=/d/research/conjecture2/tools/bin/geng; D=/d/research/conjecture3/hunt4b_sweep/leads/satkc
p() { $G -cq $1 | $D/degf $3 2> b8r/$2.degf | FREEONLY=1 $D/free16 3 | CMIN=8 MAXR=15 $D/basechk8 8 x > b8r/$2.out 2> b8r/$2.err; }
cd $D
p "-d2 -D5 14 21:21" n14k1 1; p "-d3 -D6 13 21:21" n13k0 0; p "-d1 -D6 13 19:19" n13k2 2; p "-d1 -D6 13 20:20" n13k1 1
echo done > b8r/all2.done
