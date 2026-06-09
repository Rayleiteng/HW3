import matplotlib.pyplot as plt

input_file = "heat_result.dat"
output_file = "heat_evolution.png"
steps_to_plot = [0, 1000, 2500, 5000, 7500, 10000]

snapshots = {}
xs = []
us = []

with open(input_file) as f:
    for line in f:
        line = line.strip()
        if not line:
            continue

        if line.startswith("#"):
            fields = line.split()
            step = int(fields[2])
            time = float(fields[4])
            xs = []
            us = []
            snapshots[step] = (time, xs, us)
        else:
            x, u = line.split()
            xs.append(float(x))
            us.append(float(u))

plt.figure(figsize=(8, 5))

for step in steps_to_plot:
    if step in snapshots:
        time, xs, us = snapshots[step]
        plt.plot(xs, us, linewidth=2, label=f"step {step}, t={time:.3e}")

plt.plot([0.0, 1.0], [1.0, 0.0], "k--", linewidth=1.5, label="steady state")
plt.xlabel("x")
plt.ylabel("u(x,t)")
plt.title("1D Heat Diffusion Evolution (parellel, local)")
plt.grid(True, linestyle="--", linewidth=0.5)
plt.legend()
plt.tight_layout()
plt.savefig(output_file, dpi=200)

print(f"Wrote {output_file}")
