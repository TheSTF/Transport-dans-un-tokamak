# scripts/plot_mask.py
import numpy as np
import matplotlib.pyplot as plt

data = np.loadtxt("mask.csv", delimiter=",", skiprows=2)
R = np.unique(data[:, 0])
Z = np.unique(data[:, 1])
if data.shape[0] != len(R) * len(Z):
    raise ValueError(
        f"Grille CSV non reguliere : {data.shape[0]} lignes != {len(R)}x{len(Z)}"
    )
M = data[:, 2].reshape(len(Z), len(R))

plt.figure(figsize=(5, 7))
plt.pcolormesh(R, Z, M, shading="nearest", cmap="viridis")
plt.gca().set_aspect("equal")
plt.xlabel("R [m]")
plt.ylabel("Z [m]")
plt.title(f"Masque plasma ({len(R)}x{len(Z)})")
plt.tight_layout()
plt.savefig("mask.png", dpi=150)
