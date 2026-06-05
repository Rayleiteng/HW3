# Exercise 1 Analysis

For the local runs with N = 1, 2, 4, and 8 processes, the order of the per-rank `Hello`
lines is not guaranteed to be deterministic. When N = 1 there is only one process, so the
output is necessarily ordered. For N > 1, all MPI processes execute concurrently, and the
order in which their `printf` output appears depends on process scheduling, startup timing,
stdout buffering, and how MPI forwards output to the terminal. The `MPI_Barrier` only
guarantees that rank 0 prints the final summary after every process has reached the barrier;
it does not force the individual per-rank lines to appear in rank order.

On the cluster, the same behavior is expected. When all processes run on one node, the
per-rank line order is still not guaranteed because the processes are scheduled independently.
When the processes are distributed across different nodes using SLURM, the output order may
be even less predictable because stdout is collected from multiple machines and network
timing also affects when each line reaches the output file. The hostnames printed by the
program show which ranks share a node and which ranks are placed on different nodes. The
`MPI_Barrier` makes rank 0 execute the summary only after every rank has reached the
synchronization point after printing its check-in line. However, the exact order in the final
captured stdout can still be affected by the MPI launcher and SLURM's output collection.
