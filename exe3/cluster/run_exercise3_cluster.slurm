#!/bin/bash
#SBATCH --job-name=hw3_exercise3
#SBATCH --partition=cpu
#SBATCH --nodes=2
#SBATCH --ntasks=4
#SBATCH --ntasks-per-node=2
#SBATCH --time=00:05:00
#SBATCH --output=exercise3_cluster.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

mpicc distributed_file.c -O2 -Wall -Wextra -o distributed_file -lm
mpirun -np 4 --map-by ppr:2:node ./distributed_file data_in.dat data_out.dat

printf "Generated data_out.dat with "
wc -l data_out.dat
