#!/bin/bash
#SBATCH --job-name=hw3_hello_1node
#SBATCH --partition=cpu
#SBATCH --nodes=1
#SBATCH --ntasks=8
#SBATCH --time=00:05:00
#SBATCH --output=hello_slurm.out

set -euo pipefail

if command -v module >/dev/null 2>&1; then
	module load OpenMPI/4.1.1-GCC-10.3.0
fi

cd "$SLURM_SUBMIT_DIR"
make

for n in 1 2 4 8; do
	printf '\n--- local cluster node test: np %s, nodes 1 ---\n' "$n"
	mpirun -np "$n" ./hello
done
