import csv
import sys
from collections import defaultdict
from pathlib import Path

import matplotlib.pyplot as plt


def read_rows(path):
    with Path(path).open("r", encoding="utf-8") as input_file:
        return list(csv.DictReader(input_file))


def main():
    input_file = sys.argv[1] if len(sys.argv) > 1 else "timings_local.csv"
    rows = read_rows(input_file)

    seq_time = {}
    par_times = defaultdict(dict)
    for row in rows:
        M = int(row["M"])
        p = int(row["processes"])
        t = float(row["time_seconds"])
        if row["implementation"] == "seq":
            seq_time[M] = t
        else:
            par_times[M][p] = t

    sizes = sorted(par_times)

    fig, axes = plt.subplots(1, 3, figsize=(15, 4))
    for M in sizes:
        ps = sorted(par_times[M])
        times = [par_times[M][p] for p in ps]
        baseline = par_times[M][1]
        speedups = [baseline / par_times[M][p] for p in ps]
        efficiencies = [speedups[i] / ps[i] for i in range(len(ps))]

        axes[0].plot(ps, times, marker="o", label=f"M={M}")
        axes[1].plot(ps, speedups, marker="o", label=f"M={M}")
        axes[2].plot(ps, efficiencies, marker="o", label=f"M={M}")

    axes[0].set_title("Execution Time")
    axes[0].set_xlabel("Processes")
    axes[0].set_ylabel("Time (s)")
    axes[0].set_yscale("log")

    axes[1].set_title("Speedup")
    axes[1].set_xlabel("Processes")
    axes[1].set_ylabel("T1 / Tp")

    axes[2].set_title("Efficiency")
    axes[2].set_xlabel("Processes")
    axes[2].set_ylabel("Speedup / p")

    for ax in axes:
        ax.grid(True, linestyle="--", linewidth=0.5)
        ax.set_xticks([1, 2, 4, 8, 16])

    axes[2].legend(fontsize=8, loc="best")
    fig.tight_layout()
    output = Path(input_file).with_suffix(".png")
    fig.savefig(output, dpi=200)
    print(f"Wrote {output}")


if __name__ == "__main__":
    main()
