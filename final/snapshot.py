import numpy as np
import matplotlib.pyplot as plt

N = 4000
data_dir = f"{N}x{N}"

fig, axes = plt.subplots(1, 3, figsize=(15, 4))

files = ["initial.bin", "half.bin", "final.bin"]
titles = [
    "Time_step = 0",
    "Time_step = 0.5",
    "Time_step = 1.0",
]

for ax, fname, title in zip(axes, files, titles):
    data = np.fromfile(f"{data_dir}/{fname}", dtype=np.float64).reshape(N, N)
    im = ax.imshow(data, origin="lower", cmap="inferno", extent=[-0.5, 0.5, -0.5, 0.5])
    ax.set_title(title)
    plt.colorbar(im, ax=ax)

plt.tight_layout()
# plt.savefig(f"Advection_Lax_Parallel_Snapshot_{N}x{N}.png", dpi=150)
# plt.savefig(f"Advection_First_Order_Parallel_Snapshot_{N}x{N}.png", dpi=150)
plt.savefig(f"Advection_Lax_Serial_Snapshot_{N}x{N}.png", dpi=150)
