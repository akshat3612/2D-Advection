import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import glob


# User parameters
N = 3200
data_dir = f"{N}x{N}"
fps = 20


# Load file list
files = sorted(glob.glob(f"{data_dir}/valueStep*.bin"))
assert len(files) > 0, "No data files found."


# Initial frame
data = np.fromfile(files[0], dtype=np.float64).reshape(N, N)
data /= np.max(data)


fig, ax = plt.subplots()
im = ax.imshow(
    data,
    origin="lower",
    cmap="inferno",
    interpolation="nearest",
    extent=[-0.5, 0.5, -0.5, 0.5],
)
ax.set_title("2D Advection")
plt.colorbar(im, ax=ax)


# Update function
def update(frame):
    data = np.fromfile(frame, dtype=np.float64).reshape(N, N)
    im.set_array(data)
    return [im]


# Animate
anim = FuncAnimation(fig, update, frames=files, interval=1000 // fps, blit=True)


# Save or show
anim.save(f"advection{N}x{N}.gif", writer="pillow", fps=fps)
# plt.show()
