import csv
from pathlib import Path

import matplotlib.pyplot as plt


runs = {
    "1 node": Path("cluster_1node/timings_cluster.csv"),
    "2 nodes": Path("cluster/timings_cluster.csv"),
    "4 nodes": Path("cluster_4nodes/timings_cluster.csv"),
}

fig, axes = plt.subplots(1, 3, figsize=(15, 4))

for label, path in runs.items():
    par_times = {}
    with path.open("r", encoding="utf-8") as input_file:
        for row in csv.DictReader(input_file):
            if row["implementation"] != "par":
                continue
            M = int(row["M"])
            p = int(row["processes"])
            par_times.setdefault(M, {})[p] = float(row["time_seconds"])

    sizes = sorted(M for M, times in par_times.items() if 1 in times and 16 in times)
    t16 = [par_times[M][16] for M in sizes]
    s16 = [par_times[M][1] / par_times[M][16] for M in sizes]
    e16 = [speedup / 16.0 for speedup in s16]

    axes[0].plot(sizes, t16, marker="o", label=label)
    axes[1].plot(sizes, s16, marker="o", label=label)
    axes[2].plot(sizes, e16, marker="o", label=label)

axes[0].set_title("Runtime at p=16")
axes[0].set_ylabel("Time (s)")
axes[0].set_yscale("log")

axes[1].set_title("Speedup at p=16")
axes[1].set_ylabel("T1 / T16")

axes[2].set_title("Efficiency at p=16")
axes[2].set_ylabel("Speedup / 16")

for ax in axes:
    ax.set_xlabel("M")
    ax.set_xscale("log", base=2)
    ax.grid(True, linestyle="--", linewidth=0.5)
    ax.legend(fontsize=8)

fig.tight_layout()
fig.savefig("node_count_comparison.png", dpi=200)
print("Wrote node_count_comparison.png")
