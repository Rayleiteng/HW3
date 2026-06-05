#!/bin/bash
#SBATCH --job-name=hw3_hello_2nodes
#SBATCH --partition=cpu
#SBATCH --nodes=2
#SBATCH --ntasks=8
#SBATCH --ntasks-per-node=4
#SBATCH --time=00:05:00
#SBATCH --output=hello_2nodes.out

set -euo pipefail

if command -v module >/dev/null 2>&1; then
	module load OpenMPI/4.1.1-GCC-10.3.0
fi

cd "$SLURM_SUBMIT_DIR"
make

for n in 2 4 8; do
	printf '\n--- multi-node cluster test: np %s, nodes 2 ---\n' "$n"
	mpirun -np "$n" ./hello
done
