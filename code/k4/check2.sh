#!/bin/bash
# second check: direct small-n test, then program 2 on every level c=1..7 (plain geng) and c=8 (gengp generator)
cd /d/research/conjecture3/hard_attempts/ma_k4
./direct.sh
for c in 1 2 3 4 5 6 7; do ./runp2.sh $c 10 8 plain; done
./runp2.sh 8 10 32 pruned
for d in p2/c*_*; do cat $d/*.err | awk -v d=$d '{for(i=1;i<NF;i++){if($i=="bases")b+=$(i+1); if($i=="nu=K-1")e+=$(i+1); if($i=="saturated")s+=$(i+1); if($i=="U")u+=$(i+1)}} END{printf "%s U %d bases %d nu=3 %d sat %d\n",d,u,b,e,s}'; done > p2/SUMMARY
for c in 1 2 3 4 5 6 7; do cat lv/K4c$c/*.err | awk -v c=$c '{for(i=1;i<NF;i++){if($i=="bases")b+=$(i+1); if($i=="nu=K-1")e+=$(i+1); if($i=="saturated")s+=$(i+1)}} END{printf "basek c=%d bases %d nu=3 %d sat %d\n",c,b,e,s}'; done > lv/SUMMARY; cat lv/K4c8/SUMMARY >> lv/SUMMARY
echo done > p2/ALL.done
