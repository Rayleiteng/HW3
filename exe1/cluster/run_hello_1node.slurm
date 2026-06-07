#!/bin/bash
#SBATCH --job-name=hw3_hello_1node
#SBATCH --partition=cpu
#SBATCH --nodes=1
#SBATCH --ntasks=8
#SBATCH --time=00:05:00
#SBATCH --output=hello_1node.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

mpicc hello.c -o hello_1node

for n in 1 2 4 8; do
	printf '\n--- local cluster node test: np %s, nodes 1 ---\n' "$n"
	mpirun -np "$n" ./hello_1node
done
