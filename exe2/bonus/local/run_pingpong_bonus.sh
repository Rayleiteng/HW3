#!/bin/sh
set -eu

mpicc pingpong_bonus.c -O2 -Wall -Wextra -o pingpong_bonus

for mode in send ssend bsend
do
    output="results_${mode}.csv"
    echo "# doubles,bytes,avg_round_trip_seconds" > "$output"
    for n in 1 4 16 64 256 1024 4096 16384 65536
    do
        mpirun -np 2 ./pingpong_bonus "$n" "$mode" >> "$output"
    done
done
