import numpy as np
import matplotlib.pyplot as plt


def combine_outputs(N, nprocs, filename_prefix, data_dir):
    """
    Combine binary outputs from multiple MPI ranks into a single array.
    """
    square_length = int(np.sqrt(nprocs))
    result = np.zeros((N, N))
    nl = (N // nprocs) * square_length

    for mype in range(nprocs):
        # Calculate domain boundaries (matching your C code EXACTLY)
        x_start = nl * (mype % square_length) + 1
        x_end = nl * ((mype % square_length) + 1)

        if mype % square_length == (nprocs - 1) % square_length and x_end < N:
            x_end = N

        y_start = nl * (mype // square_length) + 1
        y_end = nl * ((mype // square_length) + 1)

        if mype >= (nprocs - square_length) and y_end < N:
            y_end = N

        x_size = x_end - x_start + 1
        y_size = y_end - y_start + 1

        # Read the rank file
        rank_file = f"{data_dir}/{filename_prefix}_rank{mype}.bin"
        data = np.fromfile(rank_file, dtype=np.float64)

        # Check if we got the expected amount of data
        expected_size = y_size * x_size
        if len(data) != expected_size:
            print(
                f"Warning: Rank {mype} expected {expected_size} elements, got {len(data)}"
            )

        data = data.reshape(y_size, x_size)

        # Place into the global array (convert to 0-indexed)
        # Note: y_start-1:y_end gives indices [y_start-1, y_start, ..., y_end-1]
        result[y_start - 1 : y_end, x_start - 1 : x_end] = data

    return result


# Parameters
N = 4000
nprocs = 4  # Number of MPI processes used
data_dir = f"{N}x{N}"

# Create the plot
fig, axes = plt.subplots(1, 3, figsize=(15, 4))

file_prefixes = ["initial", "half", "final"]
titles = [
    "Time_step = 0",
    "Time_step = 0.5",
    "Time_step = 1.0",
]

for ax, prefix, title in zip(axes, file_prefixes, titles):
    # Combine data from all ranks
    data = combine_outputs(N, nprocs, prefix, data_dir)

    # Plot
    im = ax.imshow(data, origin="lower", cmap="inferno", extent=[-0.5, 0.5, -0.5, 0.5])
    ax.set_title(title)
    ax.set_xlabel("x")
    ax.set_ylabel("y")
    plt.colorbar(im, ax=ax)

plt.tight_layout()
plt.savefig(f"Advection_Lax_Hybrid_Snapshot_{N}x{N}.png", dpi=150)
plt.show()
