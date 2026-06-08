import sys
from pathlib import Path

import matplotlib.pyplot as plt


def read_snapshots(path):
    snapshots = []
    step = None
    time = None
    xs = []
    us = []

    for line in Path(path).read_text().splitlines():
        line = line.strip()
        if not line:
            if step is not None and xs:
                snapshots.append((step, time, xs, us))
            step = None
            time = None
            xs = []
            us = []
            continue

        if line.startswith("#"):
            fields = line.split()
            step = int(fields[2])
            time = float(fields[4])
        else:
            x, u = line.split()
            xs.append(float(x))
            us.append(float(u))

    if step is not None and xs:
        snapshots.append((step, time, xs, us))

    return snapshots


def main():
    input_file = sys.argv[1] if len(sys.argv) > 1 else "heat_result.dat"
    output_file = sys.argv[2] if len(sys.argv) > 2 else "heat_evolution.png"

    snapshots = read_snapshots(input_file)
    desired_steps = [0, 1000, 2500, 5000, 7500, 10000]
    by_step = {step: (time, xs, us) for step, time, xs, us in snapshots}
    selected = [step for step in desired_steps if step in by_step]
    if not selected:
        selected = [snapshots[0][0], snapshots[-1][0]]

    plt.figure(figsize=(8, 5))
    for step in selected:
        time, xs, us = by_step[step]
        plt.plot(xs, us, linewidth=2, label=f"step {step}, t={time:.3e}")

    plt.plot([0.0, 1.0], [1.0, 0.0], "k--", linewidth=1.5, label="steady state")
    plt.xlabel("x")
    plt.ylabel("u(x,t)")
    plt.title("1D Heat Diffusion Evolution")
    plt.grid(True, linestyle="--", linewidth=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(output_file, dpi=200)
    print(f"Wrote {output_file}")


if __name__ == "__main__":
    main()
