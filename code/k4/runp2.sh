#!/bin/bash
# runp2.sh C P SPLIT GEN : program 2 on excess level C. GEN=plain (nauty geng, no hook) or pruned (gengp).
C=$1; P=$2; SPLIT=${3:-1}; GEN=${4:-plain}; D0=p2/c${C}_$GEN; mkdir -p $D0
jobs() { for n in $(seq 1 $((2*C))); do
  if [ $n -eq 1 ]; then echo "1 0:0 0 1"; continue; fi
  D=$((2*C+3-n)); [ $D -gt $((n-1)) ] && D=$((n-1)); [ $D -lt 1 ] && continue
  m=1; [ $n -ge $((2*C-4)) ] && [ $n -ge 10 ] && m=$SPLIT
  for r in $(seq 0 $((m-1))); do echo "-d1 -D$D $n $((n-1)):$((n+C)) $r $m"; done; done; }
one() { set -- $1; if [ "$1" = "1" ]; then a="1 0:0"; r=0; m=1; tag=n1_0of1; else a="$1 $2 $3 $4"; r=$5; m=$6; tag=n$3_${r}of$m; fi
  f=$D0/$tag; [ -s $f.err ] && grep -q "^PROG2" $f.err && return
  if [ $GEN = plain ]; then /d/research/conjecture2/tools/bin/geng -cq $a $r/$m 2>/dev/null; else PR_NU=3 PR_C=$((C+1)) ./gengp.exe -cq $a $r/$m 2>/dev/null; fi | ./prog2.exe 4 $C > $f.out 2> $f.tmp && mv $f.tmp $f.err; }
export -f one; export C D0 GEN
jobs | xargs -P $P -I{} bash -c 'one "{}"'
echo done > $D0/ALL.done
