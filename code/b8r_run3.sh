#!/bin/bash
# n_B = 13, one extra copy: split in halves, run in parallel with run2.sh
G=/d/research/conjecture2/tools/bin/geng; D=/d/research/conjecture3/hunt4b_sweep/leads/satkc; cd $D
$G -cq -d1 -D6 13 20:20 $1/2 | $D/degf 1 2> b8r/n13k1h$1.degf | FREEONLY=1 $D/free16 3 | CMIN=8 MAXR=15 $D/basechk8 8 x > b8r/n13k1h$1.out 2> b8r/n13k1h$1.err
