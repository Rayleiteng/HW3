#!/bin/sh
set -eu

export OMPI_ALLOW_RUN_AS_ROOT=1
export OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1

mpicc heat_blocking_seq.c -O2 -Wall -Wextra -o heat_blocking_seq -lm
mpicc heat_blocking_par.c -O2 -Wall -Wextra -o heat_blocking_par -lm

./heat_blocking_seq 1.0 0.01 1024 10000 100 1.0 0.0 0.0 heat_result_seq.dat > heat_seq.out
mpirun -np 4 ./heat_blocking_par 1.0 0.01 1024 10000 100 1.0 0.0 0.0 heat_result.dat > heat_par.out

python3 plot_heat.py
