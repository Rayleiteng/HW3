# Exercise 2 Bonus

This optional version compares three point-to-point send modes:

- `send`: `MPI_Send`
- `ssend`: `MPI_Ssend`
- `bsend`: `MPI_Bsend`

Run on the cluster with:

```bash
sbatch run_pingpong_bonus_cluster_2nodes.slurm
```

The script writes:

- `results_send_cluster_2nodes.csv`
- `results_ssend_cluster_2nodes.csv`
- `results_bsend_cluster_2nodes.csv`
