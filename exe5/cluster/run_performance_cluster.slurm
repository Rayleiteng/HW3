#!/bin/bash
#SBATCH --job-name=hw3_heat_perf
#SBATCH --partition=cpu
#SBATCH --nodes=4
#SBATCH --ntasks=16
#SBATCH --ntasks-per-node=4
#SBATCH --time=04:00:00
#SBATCH --output=performance_cluster.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

NT="${NT:-10000}"
SIZES="${SIZES:-1024 4096 16384 65536 1048576 16777216}"
PROCS="${PROCS:-1 2 4 8 16}"

mpicc heat_blocking_seq.c -O2 -Wall -Wextra -o heat_blocking_seq -lm
mpicc heat_blocking_par.c -O2 -Wall -Wextra -o heat_blocking_par -lm

echo "implementation,M,Nt,processes,time_seconds,max_error" > timings_cluster.csv

for M in $SIZES
do
    printf "Running sequential M=%s Nt=%s\n" "$M" "$NT"
    ./heat_blocking_seq "$M" "$NT" "$((NT + 1))" none > seq.tmp
    time_seconds=$(awk -F= '/time_seconds/ {print $2}' seq.tmp)
    max_error=$(awk -F= '/max_error/ {print $2}' seq.tmp)
    printf "seq,%s,%s,1,%s,%s\n" "$M" "$NT" "$time_seconds" "$max_error" >> timings_cluster.csv

    for p in $PROCS
    do
        if [ $((M % p)) -ne 0 ]; then
            continue
        fi
        printf "Running parallel M=%s Nt=%s p=%s\n" "$M" "$NT" "$p"
        mpirun -np "$p" ./heat_blocking_par "$M" "$NT" "$((NT + 1))" none > par.tmp
        time_seconds=$(awk -F= '/time_seconds/ {print $2}' par.tmp)
        max_error=$(awk -F= '/max_error/ {print $2}' par.tmp)
        printf "par,%s,%s,%s,%s,%s\n" "$M" "$NT" "$p" "$time_seconds" "$max_error" >> timings_cluster.csv
    done
done

rm -f seq.tmp par.tmp
cat timings_cluster.csv
