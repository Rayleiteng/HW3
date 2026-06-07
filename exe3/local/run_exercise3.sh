#!/bin/sh
set -eu

mpicc distributed_file.c -O2 -Wall -Wextra -o distributed_file
mpirun -np 4 ./distributed_file data_in.dat data_out.dat
cat data_out.dat
