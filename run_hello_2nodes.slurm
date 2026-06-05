#!/bin/bash
#SBATCH --job-name=hw3_hello_2nodes
#SBATCH --partition=cpu-x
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

printf '\n--- multi-node cluster test: np 2, nodes 2 ---\n'
srun -n 2 --nodes=2 --ntasks-per-node=1 ./hello

printf '\n--- multi-node cluster test: np 4, nodes 2 ---\n'
srun -n 4 --nodes=2 --ntasks-per-node=2 ./hello

printf '\n--- multi-node cluster test: np 8, nodes 2 ---\n'
srun -n 8 --nodes=2 --ntasks-per-node=4 ./hello
