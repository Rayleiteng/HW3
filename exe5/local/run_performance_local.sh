#!/bin/sh
set -eu

export OMPI_ALLOW_RUN_AS_ROOT=1
export OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1

NT="${NT:-500}"
SIZES="${SIZES:-1024 4096 16384 65536 1048576}"
PROCS="${PROCS:-1 2 4 8 16}"

mpicc heat_blocking_seq.c -O2 -Wall -Wextra -o heat_blocking_seq -lm
mpicc heat_blocking_par.c -O2 -Wall -Wextra -o heat_blocking_par -lm

echo "implementation,M,Nt,processes,time_seconds,max_error" > timings_local.csv

for M in $SIZES
do
    ./heat_blocking_seq "$M" "$NT" "$((NT + 1))" none > seq.tmp
    time_seconds=$(awk -F= '/time_seconds/ {print $2}' seq.tmp)
    max_error=$(awk -F= '/max_error/ {print $2}' seq.tmp)
    printf "seq,%s,%s,1,%s,%s\n" "$M" "$NT" "$time_seconds" "$max_error" >> timings_local.csv

    for p in $PROCS
    do
        if [ $((M % p)) -ne 0 ]; then
            continue
        fi
        mpirun --oversubscribe -np "$p" ./heat_blocking_par "$M" "$NT" "$((NT + 1))" none > par.tmp
        time_seconds=$(awk -F= '/time_seconds/ {print $2}' par.tmp)
        max_error=$(awk -F= '/max_error/ {print $2}' par.tmp)
        printf "par,%s,%s,%s,%s,%s\n" "$M" "$NT" "$p" "$time_seconds" "$max_error" >> timings_local.csv
    done
done

rm -f seq.tmp par.tmp
python3 plot_performance.py timings_local.csv
