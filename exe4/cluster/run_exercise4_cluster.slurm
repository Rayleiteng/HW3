#!/bin/bash
#SBATCH --job-name=hw3_heat_blocking
#SBATCH --partition=cpu
#SBATCH --nodes=2
#SBATCH --ntasks=4
#SBATCH --ntasks-per-node=2
#SBATCH --time=00:20:00
#SBATCH --output=heat_cluster.out

set -euo pipefail

source /etc/profile.d/z00_lmod.sh
module load OpenMPI/4.1.1-GCC-10.3.0

cd "$SLURM_SUBMIT_DIR"

mpicc heat_blocking_seq.c -O2 -Wall -Wextra -o heat_blocking_seq -lm
mpicc heat_blocking_par.c -O2 -Wall -Wextra -o heat_blocking_par -lm

./heat_blocking_seq 1024 10000 100 heat_result_seq.dat > heat_seq.out
mpirun -np 4 --map-by ppr:2:node ./heat_blocking_par 1024 10000 100 heat_result.dat > heat_par.out

printf "\n--- sequential ---\n"
cat heat_seq.out

printf "\n--- parallel ---\n"
cat heat_par.out

printf "\n--- output files ---\n"
ls -lh heat_result_seq.dat heat_result.dat
