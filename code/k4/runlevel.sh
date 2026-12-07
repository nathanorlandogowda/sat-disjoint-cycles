#!/bin/bash
# runlevel.sh K C NJOBS [SPLIT] : all bases of excess exactly C (n_B = 1..2C) for K, chunked; skips chunks already done.
# Each chunk: gengp (PR_NU=K-1, PR_C=C+1) | basek K C C  -> lv/K<K>c<C>/n<n>_<r>of<m>.{out,err}; .err non-empty only when finished.
K=$1; C=$2; P=$3; SPLIT=${4:-1}; D0=lv/K${K}c${C}; mkdir -p $D0
jobs() { for n in $(seq 1 $((2*C))); do
  if [ $n -eq 1 ]; then echo "1 0:0 0 1"; continue; fi
  D=$((2*C+3-n)); [ $D -gt $((n-1)) ] && D=$((n-1)); [ $D -lt 1 ] && continue
  m=1; [ $n -ge $((2*C-4)) ] && [ $n -ge 10 ] && m=$SPLIT
  for r in $(seq 0 $((m-1))); do echo "-d1 -D$D $n $((n-1)):$((n+C)) $r $m"; done; done; }
one() { set -- $1; if [ "$1" = "1" ]; then a="1 0:0"; r=0; m=1; tag=n1_0of1; else a="$1 $2 $3 $4"; r=$5; m=$6; tag=n$3_${r}of$m; fi
  f=$D0/$tag; [ -s $f.err ] && grep -q "^K=" $f.err && return
  PR_NU=$((K-1)) PR_C=$((C+1)) ./gengp.exe -cq $a $r/$m 2>/dev/null | ./basek.exe $K $C $C > $f.out 2> $f.tmp && mv $f.tmp $f.err; }
export -f one; export K C D0
jobs | xargs -P $P -I{} bash -c 'one "{}"'
echo done > $D0/ALL.done
