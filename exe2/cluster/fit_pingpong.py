import numpy as np

data = np.loadtxt("results_cluster_2nodes.csv", delimiter=",", comments="#")

bytes_ = data[:, 1]
times = data[:, 2]

# T(n) = 2(alpha + beta*n_bytes) = c + m*n_bytes
m, c = np.polyfit(bytes_, times, 1)
alpha = c / 2.0
beta = m / 2.0
bandwidth_mb_s = 1.0 / beta / 1e6

print(f"alpha_seconds={alpha:.12e}")
print(f"alpha_microseconds={alpha * 1e6:.6f}")
print(f"beta_seconds_per_byte={beta:.12e}")
print(f"bandwidth_MB_per_s={bandwidth_mb_s:.6f}")
