---
geometry: margin=0.6in
header-includes:
  - \usepackage{graphicx}
  - \usepackage{float}
---

# Project 1, Milestone 2: Parallel Advection Solvers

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
| Compiler | GCC 8.5.0 |
| Flags | `-O3 -fopenmp -lm` |

### Simulation Parameters

| Parameter | Value |
|-----------|-------|
| Domain Length (L) | 1.0 m |
| Velocity u | 1.0 m/s |
| Velocity v | 1.0 m/s |
| Total Time (T) | 1.0 s |
| Initial Condition | $C(x,y,0) = e^{-100(x^2 + y^2)}$ |
| Grid Spacing | $\delta x = L/(N-1)$ |
| Time Step (Lax and First-Order Upwind) | $\delta t = 0.25 \cdot \delta x / \sqrt{u^2 + v^2}$ |
| Time Step (Second-Order Upwind) | $\delta t = 0.05 \cdot \delta x / \sqrt{u^2 + v^2}$ |

---

## Numerical Methods

### Lax Scheme

$$C_{i,j}^{n+1} = \frac{1}{4}(C_{i-1,j}^n + C_{i+1,j}^n + C_{i,j-1}^n + C_{i,j+1}^n) - \frac{\Delta t}{2\Delta x}[u(C_{i+1,j}^n - C_{i-1,j}^n) + v(C_{i,j+1}^n - C_{i,j-1}^n)]$$

### First-Order Upwind (for u, v > 0)

$$C_{i,j}^{n+1} = C_{i,j}^n - \frac{\Delta t}{\Delta x}[u(C_{i,j}^n - C_{i-1,j}^n) + v(C_{i,j}^n - C_{i,j-1}^n)]$$

### Second-Order Upwind (for u, v > 0)

$$C_{i,j}^{n+1} = C_{i,j}^n - \frac{\Delta t}{2\Delta x}[u(3C_{i,j}^n - 4C_{i-1,j}^n + C_{i-2,j}^n) + v(3C_{i,j}^n - 4C_{i,j-1}^n + C_{i,j-2}^n)]$$

---

## Verification

For each solver, three images are shown using parameters: L=1.0m, u=v=1.0 m/s, T=1.0s at resolution 3200 x 3200.

### Lax Serial (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_Lax_Serial_Snapshot_3200x3200.png}
\end{center}

### Lax Parallel - 4 Cores (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_Lax_Parallel_Snapshot_3200x3200.png}
\end{center}

### First-Order Upwind Serial (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_First_Order_Serial_Snapshot_3200x3200.png}
\end{center}

### First-Order Upwind Parallel - 4 Cores (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_First_Order_Parallel_Snapshot_3200x3200.png}
\end{center}

\newpage

### Second-Order Upwind Serial (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_Second_Order_Serial_Snapshot_3200x3200.png}
\end{center}

### Second-Order Upwind Parallel - 4 Cores (3200 x 3200)

\begin{center}
\includegraphics[width=\textwidth]{Advection_Second_Order_Parallel_Snapshot_3200x3200.png}
\end{center}

#### The images for **Second-Order Upwind** Method is generated with using $\delta t = 0.05 \cdot \delta x / \sqrt{u^2 + v^2}$

\newpage

### Verification Observations

1. **Advection Direction**: The Gaussian pulse advects diagonally at 45 degrees as expected for u = v = 1.0 m/s
2. **Periodic Boundaries**: The pulse correctly wraps around domain edges via periodic boundary conditions
3. **Numerical Diffusion**: 
   - Lax scheme shows the most diffusion (pulse spreads significantly)
   - First-order upwind shows moderate diffusion
   - Second-order upwind best preserves the pulse shape
4. **Serial vs Parallel**: Outputs are identical, confirming parallel correctness

---

## Performance

### Table 1: Scaling - Lax Method (3200 x 3200)

| Cores | Problem Size | Grind Rate (x ${10^9}$ cells/sec) | Parallel Speedup |
|:-----:|:------------:|:----------------------------:|:----------------:|
| 1     | 3200 x 3200  | 0.633                        | 1.00             |
| 2     | 3200 x 3200  | 1.155                        | 1.83             |
| 4     | 3200 x 3200  | 2.477                        | 3.91             |
| 8     | 3200 x 3200  | 2.767                        | 4.37             |
| 16    | 3200 x 3200  | 4.269                        | 6.75             |
| 32    | 3200 x 3200  | 7.863                        | 12.43            |

**Table 1 Analysis**: Strong scaling at 3200x3200 shows reasonable speedup up to 32 cores, achieving 12.43x speedup (38.8% parallel efficiency). The sub-linear scaling maybe due to memory bandwidth limitations and synchronization overhead at the ghost cell update step.

---

### Table 2: Scaling - Lax Method (200 x 200)

| Cores | Problem Size | Grind Rate (x ${10^9}$ cells/sec) | Parallel Speedup |
|:-----:|:------------:|:----------------------------:|:----------------:|
| 1     | 200 x 200    | 0.827                        | 1.00             |
| 2     | 200 x 200    | 1.436                        | 1.74             |
| 4     | 200 x 200    | 2.419                        | 2.92             |
| 8     | 200 x 200    | 3.566                        | 4.31             |
| 16    | 200 x 200    | 4.107                        | 4.97             |
| 32    | 200 x 200    | 2.280                        | 2.76             |

**Table 2 Analysis**: The small 200x200 problem demonstrates poor strong scaling. At 32 cores, performance actually degrades (speedup drops to 2.76x) probably because thread management overhead dominates the small computational workload. This highlights the importance of problem size for efficient parallelization.

---

\newpage

### Table 3: Scaling - Lax Method for Specified Cores and Problem-Size

| Cores | Problem Size     | Grind Rate (x ${10^9}$ cells/sec) |
|:-----:|:----------------:|:----------------------------:|
| 1     | 800 x 800        | 0.876                        |
| 2     | 1600 x 1600      | 1.224                        |
| 4     | 3200 x 3200      | 2.477                        |
| 8     | 6400 x 6400      | 2.591                        |
| 16    | 12800 x 12800    | 3.748                        |
| 32    | 25600 x 25600    | 5.814                        |

**Table 3 Analysis**: Weak scaling quadruples the problem size in each dimension as cores double (work per core increases by 8x due to N^2 grid points and approximately 2x timesteps from Courant condition). Ideal weak scaling would show constant grind rate. The increasing grind rate with more cores suggests improved cache utilization at larger problem sizes, though efficiency decreases due to communication overhead.

---

### Table 4: Method Comparison (3200 x 3200, 32 Cores)

| Problem Size | Method               | Grind Rate (x ${10^9}$ cells/sec) | Execution Time (s) |
|:------------:|:--------------------:|:----------------------------:|:------------------:|
| 3200 x 3200  | Lax                  | 7.650                        | 24.22              |
| 3200 x 3200  | First-Order Upwind   | 7.844                        | 23.62              |
| 3200 x 3200  | Second-Order Upwind  | 7.428                        | 24.95              |

**Table 4 Analysis**: All three methods achieve similar grind rates (~7.5 x 10^9 cells/sec) at 32 cores and Time Step:  $\delta t = 0.25 \cdot \delta x / \sqrt{u^2 + v^2}$. First-order upwind is slightly faster due to fewer arithmetic operations per cell. Second-order upwind is slightly slower because it accesses more neighbor cells (requires 2 ghost cell layers) and performs more floating-point operations. Despite similar performance, second-order upwind provides superior accuracy with significantly less numerical diffusion.

---

## Summary

### Key Findings

1. **Strong Scaling (Large Problem)**: 3200x3200 achieves 12.4x speedup with 32 cores, demonstrating that the problem is large enough to benefit from parallelization despite memory bandwidth constraints.

2. **Strong Scaling (Small Problem)**: 200x200 shows diminishing returns beyond 8 cores and degraded performance at 32 cores, illustrating that parallelization overhead dominates for small problems.

3. **Weak Scaling**: Grind rate increases with problem size and cores, but sub-linear scaling indicates memory bandwidth bottlenecks at larger scales.

4. **Method Comparison**: All methods have comparable computational performance. First-order upwind is marginally faster, while second-order upwind offers better accuracy at slightly higher cost.

### Implementation Details

- Used `schedule(static)` for even workload distribution across threads
- Ghost cell updates performed sequentially before each parallel timestep
- Contiguous VLA memory allocation `double (*C)[N+2]` for cache efficiency
- `restrict` pointers used to enable compiler optimizations

---
