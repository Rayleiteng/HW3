#!/bin/sh
set -eu

mpicc pingpong.c -O2 -Wall -Wextra -o pingpong

echo "# doubles,bytes,avg_round_trip_seconds" > results.csv
for n in 1 4 16 64 256 1024 4096 16384 65536
do
    mpirun -np 2 ./pingpong "$n" >> results.csv
done

python3 fit_pingpong.py results.csv > fit_local.txt
