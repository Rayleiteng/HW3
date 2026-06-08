#!/bin/bash
#SBATCH --job-name=hw3_hello_2nodes
#SBATCH --partition=cpu
#SBATCH --nodes=2
#SBATCH --ntasks=8
#SBATCH --ntasks-per-node=4
#SBATCH --time=00:05:00
#SBATCH --output=hello_2nodes.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

mpicc hello.c -o hello_2nodes

for n in 2 4 8; do
    ppn=$((n / 2))
    printf '\n--- multi-node cluster test: np %s, nodes 2 ---\n' "$n"
    mpirun -np "$n" --map-by ppr:"$ppn":node ./hello_2nodes
done
