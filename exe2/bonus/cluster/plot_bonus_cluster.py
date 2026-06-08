import csv
from pathlib import Path

import matplotlib.pyplot as plt


BASE_DIR = Path(__file__).resolve().parent


def read_results(path):
    sizes = []
    times_us = []
    with path.open("r", encoding="utf-8") as input_file:
        reader = csv.reader(row for row in input_file if not row.startswith("#"))
        for doubles, bytes_, avg_round_trip in reader:
            sizes.append(int(bytes_))
            times_us.append(float(avg_round_trip) * 1e6)
    return sizes, times_us


def main():
    modes = [
        ("send", "MPI_Send", "o"),
        ("ssend", "MPI_Ssend", "s"),
        ("bsend", "MPI_Bsend", "^"),
    ]

    plt.figure(figsize=(8, 5))
    for mode, label, marker in modes:
        sizes, times_us = read_results(BASE_DIR / f"results_{mode}_cluster_2nodes.csv")
        plt.plot(sizes, times_us, marker=marker, linewidth=2, label=label)

    plt.xscale("log", base=2)
    plt.yscale("log")
    plt.xlabel("Message size (bytes)")
    plt.ylabel("Average round-trip time (microseconds)")
    plt.title("MPI Send Mode Comparison, Cluster 2 Nodes")
    plt.grid(True, which="both", linestyle="--", linewidth=0.5)
    plt.legend()
    plt.tight_layout()

    output_path = BASE_DIR / "send_mode_comparison_cluster_2nodes.png"
    plt.savefig(output_path, dpi=200)
    print(f"Wrote {output_path}")


if __name__ == "__main__":
    main()
