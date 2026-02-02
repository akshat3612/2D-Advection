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
| Time Step | $\delta t = 10^{-4}$ |
| Number of Timesteps (NT) | 10,000 |
| Boundary Condition | Periodic |
| Initial Condition | $C(x,y,0) = 1$ for $x \in [-0.5, 0.5]$, $y \in [-0.1, 0.1]$; 0 elsewhere |

---

## Verification

For each solver configuration, three snapshots are shown at t=0.0, t=0.5, and t=1.0 using the parameters from Table 1 at resolution 4000 x 4000. The spatially-varying velocity field $(u = \sqrt{2}y, v = -\sqrt{2}x)$ creates a rotational flow that should rotate the initial rectangular pulse around the origin.

### Serial Lax (N = 4000)

\begin{center}
\includegraphics[width=0.8\textwidth]{Advection_lax_Serial_Snapshot_4000x4000.png}
\end{center}

**Figure 1:** Serial Lax solver at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### OpenMP Parallel Lax (N = 4000, 1 node, 16 cores)

\begin{center}
\includegraphics[width=0.8\textwidth]{Advection_lax_Parallel_Snapshot_4000x4000.png}
\end{center}

**Figure 2:** OpenMP Lax solver (16 threads) at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### MPI Parallel Lax (N = 4000, 4 nodes, 1 core per node)

\begin{center}
\includegraphics[width=0.8\textwidth]{Advection_lax_MPI_Snapshot_4000x4000.png}
\end{center}

**Figure 3:** MPI Lax solver (4 ranks, 2x2 grid) at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### Hybrid MPI+OpenMP Lax (N = 4000, 16 nodes, 16 cores per node)

\begin{center}
\includegraphics[width=0.8\textwidth]{Advection_lax_Hybrid_Snapshot_4000x4000.png}
\end{center}

**Figure 4:** Hybrid Lax solver (16 ranks × 16 threads) at t=0.0 (left), t=0.5 (center), t=1.0 (right)

### Verification Observations

1. **Rotational Flow**: The rectangular pulse rotates around the origin as expected from the velocity field $(u = \sqrt{2}y, v = -\sqrt{2}x)$
2. **Periodic Boundaries**: The pulse correctly wraps around domain edges via periodic boundary conditions
3. **Numerical Diffusion**: The Lax scheme shows characteristic diffusion, with the pulse spreading over time
4. **Parallel Correctness**: All parallel implementations (OpenMP, MPI, Hybrid) produce identical results to the serial version, confirming correctness

---

## Performance

All performance measurements use N=4000, $\delta t = 10^{-4}$, NT=10,000, with I/O disabled and timing only the outer timestep loop.

### Table 2: Performance Results

| Programming Model | Nodes ($N_{ranks}$) | Grid | Cores/Node | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) |
|:-----------------:|:-------------------:|:----:|:----------:|:------------------:|:------------------------------------:|
| MPI-Only | 1 | 1 | 1 | 258.717 | 0.618 |
| MPI-Only | 2 | 2x1 | 1 | 130.041 | 1.230 |
| MPI-Only | 4 | 2x2 | 1 | 67.108 | 2.384 |
| MPI-Only | 9 | 3x3 | 1 | 27.073 | 5.910 |
| MPI-Only | 16 | 4x4 | 1 | 14.811 | 10.803 |
| OpenMP-Only | 1 | 1 | 1 | 246.113 | 0.650 |
| OpenMP-Only | 1 | 1 | 2 | 126.161 | 1.268 |
| OpenMP-Only | 1 | 1 | 4 | 73.085 | 2.189 |
| OpenMP-Only | 1 | 1 | 9 | 40.820 | 3.920 |
| OpenMP-Only | 1 | 1 | 16 | 33.511 | 4.774 |
| Hybrid | 1 | 1 | 16 | 40.396 | 3.961 |
| Hybrid | 2 | 2x1 | 16 | 19.402 | 8.247 |
| Hybrid | 4 | 2x2 | 16 | 8.473 | 18.884 |
| Hybrid | 9 | 3x3 | 16 | 3.859 | 41.463 |
| Hybrid | 16 | 4x4 | 16 | 3.212 | 49.808 |

---

### OpenMP Scaling Analysis

| Cores | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup | Parallel Efficiency |
|:-----:|:------------------:|:------------------------------------:|:-------:|:-------------------:|
| 1 | 246.113 | 0.650 | 1.00 | 100.0% |
| 2 | 126.161 | 1.268 | 1.95 | 97.5% |
| 4 | 73.085 | 2.189 | 3.37 | 84.2% |
| 9 | 40.820 | 3.920 | 6.03 | 67.0% |
| 16 | 33.511 | 4.774 | 7.34 | 45.9% |

**OpenMP Analysis**: The OpenMP implementation achieves 7.34x speedup with 16 cores (45.9% parallel efficiency). The sub-linear scaling is expected due to memory bandwidth limitations on a shared-memory system—as more cores compete for the same memory bus, contention increases. The stencil computation is memory-bound, making it particularly sensitive to bandwidth saturation.

---

### MPI Scaling Analysis

| Nodes (Ranks) | Grid | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup | Parallel Efficiency |
|:-------------:|:----:|:------------------:|:------------------------------------:|:-------:|:-------------------:|
| 1 | 1 | 258.717 | 0.618 | 1.00 | 100.0% |
| 2 | 2x1 | 130.041 | 1.230 | 1.99 | 99.5% |
| 4 | 2x2 | 67.108 | 2.384 | 3.86 | 96.4% |
| 9 | 3x3 | 27.073 | 5.910 | 9.56 | 106.2% |
| 16 | 4x4 | 14.811 | 10.803 | 17.47 | 109.2% |

**MPI Analysis**: The MPI-only implementation achieves 17.47x speedup with 16 ranks (109.2% parallel efficiency). The super-linear scaling observed at higher core counts is due to improved cache utilization—as the per-rank subdomain fits better in the processor's cache hierarchy (L1/L2/L3), cache hit rates increase significantly. Each rank has dedicated memory bandwidth on its own node, eliminating the memory contention that limits shared-memory parallelism. The communication overhead from ghost cell exchanges is modest compared to the computational work, especially with the 2D domain decomposition that minimizes surface-to-volume ratio.

---

### Hybrid Scaling Analysis

| Nodes | Grid | Threads/Node | Total Cores | Execution Time (s) | Grind Rate ($\times 10^9$ cells/sec) | Speedup vs Serial |
|:-----:|:----:|:------------:|:-----------:|:------------------:|:------------------------------------:|:-----------------:|
| 1 | 1 | 16 | 16 | 40.396 | 3.961 | 6.09 |
| 2 | 2x1 | 16 | 32 | 19.402 | 8.247 | 12.68 |
| 4 | 2x2 | 16 | 64 | 8.473 | 18.884 | 29.05 |
| 9 | 3x3 | 16 | 144 | 3.859 | 41.463 | 63.78 |
| 16 | 4x4 | 16 | 256 | 3.212 | 49.808 | 76.61 |

**Hybrid Analysis**: The hybrid implementation achieves the best overall performance, reaching 49.81 × $10^9$ cells/sec with 16 nodes. The combination of MPI for inter-node communication and OpenMP for intra-node parallelism leverages the strengths of both models: MPI provides scalable distributed memory parallelism while OpenMP efficiently utilizes the 16 cores within each node without the overhead of additional MPI communication. The speedup of 76.61x over serial (using 256 total cores) represents 29.9% parallel efficiency, which is reasonable given the communication overhead at this scale and the memory-bound nature of the computation.

---

\newpage

## Fastest Runtime

**Best Configuration:** Hybrid MPI+OpenMP with 16 nodes, 4x4 grid, 16 threads per node (256 total cores)

**Execution Time:** 3.212 seconds

**Grind Rate:** 49.81 × $10^9$ cells/sec

---

## Makefile Usage

```
make all         # Build everything
make omp         # Build OpenMP only
make mpi         # Build MPI only
make hybrid      # Build Hybrid only

make run_omp     # Run OpenMP (4 threads)
make run_mpi     # Run MPI (4 ranks)
make run_hybrid  # Run Hybrid (4 ranks x 16 threads)

make clean       # Remove executables
make cleanall    # Remove everything
```

## Summary

### Key Findings

1. **OpenMP Scaling**: Achieves 7.34x speedup with 16 cores (45.9% efficiency), limited by memory bandwidth contention on a single node.

2. **MPI Scaling**: Achieves 17.47x speedup with 16 ranks (109.2% efficiency). Superior to OpenMP due to distributed memory bandwidth—each rank has dedicated access to its node's memory system. Super-linear scaling at higher core counts is attributed to improved cache utilization as subdomain sizes decrease.

3. **Hybrid Scaling**: Achieves the best performance with 49.81 × $10^9$ cells/sec using 16 nodes × 16 threads. The 76.61x speedup over serial demonstrates effective combination of both parallelization strategies.

4. **Best Performance**: Hybrid configuration with 16 nodes (4x4 grid) and 16 threads per node, achieving 3.212 seconds execution time.

### Implementation Optimizations

- Contiguous memory allocation for cache efficiency
- `restrict` pointers to enable compiler optimizations
- 2D domain decomposition minimizing surface-to-volume ratio
- Static OpenMP scheduling for predictable workload distribution
- `MPI_Sendrecv` for deadlock-free ghost cell exchange

---
