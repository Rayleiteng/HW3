#!/bin/sh
set -eu

export OMPI_ALLOW_RUN_AS_ROOT=1
export OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1

mpicc distributed_file.c -O2 -Wall -Wextra -o distributed_file -lm
mpirun -np 4 ./distributed_file data_in.dat data_out.dat
