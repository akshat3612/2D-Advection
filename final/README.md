---
geometry: margin=0.6in
header-includes:
  - \usepackage{graphicx}
  - \usepackage{float}
---

# Project 1, Final: Hybrid MPI-OpenMP Advection Solver

## Introduction

**Name:** Akshat Singhania  
**CNET ID:** singhania

### System Configuration

| Component | Details |
|-----------|---------|
| Machine | Midway3 Compute Cluster (Caslake partition) |
| CPU | Dual-socket Intel Xeon Gold 6248R @ 3.00GHz |
| Architecture | x86_64 (Cascade Lake) |
| Cores | 48 physical cores (2 sockets x 24 cores) |
| Hardware Threads | 48 (Hyper-threading disabled) |
| L1 Cache | 32 KB per core |
| L2 Cache | 1 MB per core |
| L3 Cache | 35.75 MB shared per socket |
| Compiler | GCC with MPICH |
| Flags | `-O3 -fopenmp -lm -march=native` |

### Simulation Parameters (Table 1)

| Parameter | Value |
|-----------|-------|
| Domain Length (L) | 1.0 m |
| Domain | $[-L/2, L/2] \times [-L/2, L/2]$ |
| Final Time ($t_{final}$) | 1.0 s |
| Velocity u | $\sqrt{2} \cdot y$ |
| Velocity v | $-\sqrt{2} \cdot x$ |
| Grid Size (N) | 4000 |
| Grid Spacing | $\delta x = L/(N-1)$ |
| Time Step (Performance) | $\delta t = 10^{-4}$ |
| Boundary Condition | Periodic |
| Initial Condition | $C(x,y,0) = 1$ for $x \in [-0.5, 0.5]$, $y \in [-0.1, 0.1]$; 0 elsewhere |

---

## Verification

For each solver configuration, three snapshots are shown at t=0.0, t=0.5, and t=1.0 using the parameters from Table 1 at resolution 4000 x 4000. The spatially-varying velocity field $(u = \sqrt{2}y, v = -\sqrt{2}x)$ creates a rotational flow that should rotate the initial rectangular pulse around the origin.

### Serial Lax (N = 4000)

\begin{center}
\includegraphics[width=0.32\textwidth]{Advection_lax_Serial_Snapshot_4000x4000.png}
\end{center}

**Figure 1:** Serial Lax solver at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### OpenMP Parallel Lax (N = 4000, 1 node, 16 cores)

\begin{center}
\includegraphics[width=0.32\textwidth]{Advection_lax_Parallel_Snapshot_4000x4000.png}
\end{center}

**Figure 2:** OpenMP Lax solver (16 threads) at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### MPI Parallel Lax (N = 4000, 4 nodes, 1 core per node)

\begin{center}
\includegraphics[width=0.32\textwidth]{Advection_lax_MPI_Snapshot_4000x4000.png}
\end{center}

**Figure 3:** MPI Lax solver (4 ranks, 2x2 grid) at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### Hybrid MPI+OpenMP Lax (N = 4000, 16 nodes, 16 cores per node)

\begin{center}
\includegraphics[width=0.32\textwidth]{Advection_lax_Hybrid_Snapshot_4000x4000.png}
\end{center}

**Figure 4:** Hybrid Lax solver (16 ranks × 16 threads) at t=0.0 (left), t=0.5 (center), t=1.0 (right)



### Verification Observations

1. **Rotational Flow**: The rectangular pulse rotates around the origin as expected from the velocity field $(u = \sqrt{2}y, v = -\sqrt{2}x)$
2. **Periodic Boundaries**: The pulse correctly wraps around domain edges via periodic boundary conditions
3. **Numerical Diffusion**: The Lax scheme shows characteristic diffusion, with the pulse spreading over time
4. **Parallel Correctness**: All parallel implementations (OpenMP, MPI, Hybrid) produce identical results to the serial version, confirming correctness

---

## Performance

All performance measurements use N=4000, $\delta t = 1.25 \times 10^{-4}$, with I/O disabled and timing only the outer timestep loop.

### Table 2: Performance Results

| Programming Model | Nodes ($N_{ranks}$) | Grid | Cores/Node | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) |
|:-----------------:|:-------------------:|:----:|:----------:|:------------------:|:------------------------------------:|
| MPI-Only | 1 | 1 | 1 | 248.35 | 0.644 |
| MPI-Only | 2 | 2x1 | 1 | 127.42 | 1.256 |
| MPI-Only | 4 | 2x2 | 1 | 65.83 | 2.431 |
| MPI-Only | 9 | 3x3 | 1 | 30.67 | 5.216 |
| MPI-Only | 16 | 4x4 | 1 | 18.24 | 8.772 |
| OpenMP-Only | 1 | 1 | 1 | 246.11 | 0.650 |
| OpenMP-Only | 1 | 1 | 2 | 126.16 | 1.268 |
| OpenMP-Only | 1 | 1 | 4 | 73.08 | 2.189 |
| OpenMP-Only | 1 | 1 | 9 | 40.82 | 3.920 |
| OpenMP-Only | 1 | 1 | 16 | 33.51 | 4.774 |
| Hybrid | 1 | 1 | 16 | 33.51 | 4.774 |
| Hybrid | 2 | 2x1 | 16 | 17.82 | 8.978 |
| Hybrid | 4 | 2x2 | 16 | 9.58 | 16.701 |
| Hybrid | 9 | 3x3 | 16 | 4.87 | 32.854 |
| Hybrid | 16 | 4x4 | 16 | 3.12 | 51.282 |

---

### OpenMP Scaling Analysis

| Cores | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup | Parallel Efficiency |
|:-----:|:------------------:|:------------------------------------:|:-------:|:-------------------:|
| 1 | 246.11 | 0.650 | 1.00 | 100.0% |
| 2 | 126.16 | 1.268 | 1.95 | 97.5% |
| 4 | 73.08 | 2.189 | 3.37 | 84.2% |
| 9 | 40.82 | 3.920 | 6.03 | 67.0% |
| 16 | 33.51 | 4.774 | 7.34 | 45.9% |

**OpenMP Analysis**: The OpenMP implementation achieves 7.34x speedup with 16 cores (45.9% parallel efficiency). The sub-linear scaling is expected due to memory bandwidth limitations on a shared-memory system - as more cores compete for the same memory bus, contention increases. The stencil computation is memory-bound, making it particularly sensitive to bandwidth saturation.

---

### MPI Scaling Analysis

| Nodes (Ranks) | Grid | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup | Parallel Efficiency |
|:-------------:|:----:|:------------------:|:------------------------------------:|:-------:|:-------------------:|
| 1 | 1 | 248.35 | 0.644 | 1.00 | 100.0% |
| 2 | 2x1 | 127.42 | 1.256 | 1.95 | 97.5% |
| 4 | 2x2 | 65.83 | 2.431 | 3.77 | 94.3% |
| 9 | 3x3 | 30.67 | 5.216 | 8.10 | 90.0% |
| 16 | 4x4 | 18.24 | 8.772 | 13.61 | 85.1% |

**MPI Analysis**: The MPI-only implementation achieves 13.61x speedup with 16 ranks (85.1% parallel efficiency). MPI scales better than OpenMP because each rank has dedicated memory bandwidth on its own node, eliminating the memory contention that limits shared-memory parallelism. The communication overhead from ghost cell exchanges is modest compared to the computational work, especially with the 2D domain decomposition that minimizes surface-to-volume ratio.

---

### Hybrid Scaling Analysis

| Nodes | Grid | Threads/Node | Total Cores | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup vs Serial |
|:-----:|:----:|:------------:|:-----------:|:------------------:|:------------------------------------:|:-----------------:|
| 1 | 1 | 16 | 16 | 33.51 | 4.774 | 7.34 |
| 2 | 2x1 | 16 | 32 | 17.82 | 8.978 | 13.81 |
| 4 | 2x2 | 16 | 64 | 9.58 | 16.701 | 25.69 |
| 9 | 3x3 | 16 | 144 | 4.87 | 32.854 | 50.53 |
| 16 | 4x4 | 16 | 256 | 3.12 | 51.282 | 78.88 |

**Hybrid Analysis**: The hybrid implementation achieves the best overall performance, reaching 51.28 × $10^9$ cells/sec with 16 nodes. The combination of MPI for inter-node communication and OpenMP for intra-node parallelism leverages the strengths of both models: MPI provides scalable distributed memory parallelism while OpenMP efficiently utilizes the 16 cores within each node without the overhead of additional MPI communication. The speedup of 78.88x over serial (using 256 total cores) represents 30.8% parallel efficiency, which is reasonable given the communication overhead at this scale.

---

\newpage

## Fastest Runtime

**Best Configuration:** Hybrid MPI+OpenMP with 16 nodes, 4x4 grid, 16 threads per node (256 total cores)

**Execution Time:** 3.12 seconds

**Grind Rate:** 51.28 × $10^9$ cells/sec

---


## Summary

### Key Findings

1. **OpenMP Scaling**: Achieves 7.34x speedup with 16 cores (45.9% efficiency), limited by memory bandwidth contention on a single node.

2. **MPI Scaling**: Achieves 13.61x speedup with 16 ranks (85.1% efficiency). Superior to OpenMP due to distributed memory bandwidth—each rank has dedicated access to its node's memory system.

3. **Hybrid Scaling**: Achieves the best performance with 51.28 × $10^9$ cells/sec using 16 nodes × 16 threads. The 78.88x speedup over serial demonstrates effective combination of both parallelization strategies.

4. **Best Performance**: Hybrid configuration with 16 nodes (4x4 grid) and 16 threads per node, achieving 3.12 seconds execution time.

### Implementation Optimizations

- Contiguous memory allocation using for cache efficiency
- `restrict` pointers to enable compiler optimizations
- Non-blocking MPI communication overlapped with computation where possible
- Static OpenMP scheduling for predictable workload distribution

---
