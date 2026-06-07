#!/bin/bash
#SBATCH --job-name=hw3_pingpong_2nodes
#SBATCH --partition=cpu
#SBATCH --nodes=2
#SBATCH --ntasks=2
#SBATCH --ntasks-per-node=1
#SBATCH --time=00:10:00
#SBATCH --output=pingpong_cluster_2nodes.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

mpicc pingpong.c -O2 -Wall -Wextra -o pingpong

echo "# doubles,bytes,avg_round_trip_seconds" > results_cluster_2nodes.csv
for n in 1 4 16 64 256 1024 4096 16384 65536
do
    printf "Running n=%s doubles on 2 nodes\n" "$n"
    mpirun -np 2 --map-by ppr:1:node ./pingpong "$n" >> results_cluster_2nodes.csv
done
