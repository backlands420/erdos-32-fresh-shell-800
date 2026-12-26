#!/bin/bash
# job: P N0 N1 -> targets up to N0, offsets up to H(N1)=(N1-1)/2; UNSAT implies minP(N)>=7 for all N0<=N<=N1
P=$1; N0=$2; N1=$3; H=$(( (N1-1)/2 ))
s=$(date +%s)
r=$(./hs $P $N0 $H 6)
echo "block P=$P N=[$N0,$N1] $r sec=$(( $(date +%s)-s ))" >> blocks.log
