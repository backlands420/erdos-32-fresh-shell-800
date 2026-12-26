#!/bin/bash
# usage: own_run.sh offset ; N = 541+offset step 4 to 800 ; own6 at k=6 and k=7 for both halves
o=$1; out=own_$o.txt
for N in $(seq $((541+o)) 4 800); do
  grep -q "^N=$N half=O k=7" $out 2>/dev/null && continue
  for h in E O; do for k in 6 7; do ./own6 $N $h $k >> $out; done; done
done
