#!/bin/sh
# Reruns the whole result. About 15 minutes on 4 cores. Expected: every line printed ends with "solutions=0"
# (or "= 0 rem 0"), except the (4,3,10) check, which prints "ARMSTRONG CODE: YES".
set -e
g++ -O2 -DM=11 -o b11 src/bt2.cpp
g++ -O2 -DM=12 -o b12 src/bt2.cpp
g++ -O2 -o rv review/rv.cpp
python3 review/counting.py
python3 review/check.py code_4_3_10.txt 4 3
./b11 | head -1
./rv 11 3,3,3,2 11 | grep WEIGHTED
./rv 12 3,3,3,3 11 | grep WEIGHTED
for i in 0 1 2 3; do ./b12 $i 4 > b12_$i.out & done; wait
head -qn1 b12_?.out
