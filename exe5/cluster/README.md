# Exercise 5 Cluster Performance

Submit the cluster benchmark with:

```bash
sbatch run_performance_cluster.slurm
```

The provided SLURM script uses 2 nodes, 16 tasks, and 8 tasks per node.

The script writes `timings_cluster.csv` with the columns:

```text
implementation,M,Nt,processes,time_seconds,max_error
```

By default it uses the problem sizes requested in the assignment:

```text
1024 4096 16384 65536 1048576 16777216
```

and process counts:

```text
1 2 4 8 16
```

After copying `timings_cluster.csv` back locally, run:

```bash
python3 ../local/plot_performance.py timings_cluster.csv
```
