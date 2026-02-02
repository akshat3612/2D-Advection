# Project 1 Final: Hybrid MPI-OpenMP Advection Solver

**Author:** Akshat Singhania  
**Date:** Feb 1, 2026

## Overview

This project implements a 2D advection equation solver using the Lax-Friedrichs scheme with three parallelization strategies:
- **Serial**: Single-threaded baseline
- **OpenMP**: Shared-memory parallelism
- **MPI**: Distributed-memory parallelism
- **Hybrid**: Combined MPI + OpenMP

## Files

| File | Description |
|------|-------------|
| `advection_omp.c` | OpenMP parallel solver |
| `advection_mpi.c` | MPI distributed solver |
| `advection_hybrid.c` | Hybrid MPI+OpenMP solver |
| `run_parallel.sbatch` | SLURM script for OpenMP benchmarks |
| `run_mpi.sbatch` | SLURM script for MPI benchmarks |
| `run_hybrid.sbatch` | SLURM script for Hybrid benchmarks |
| `snapshot.py` | Visualization script for serial/OpenMP output |
| `snapshot_mpi.py` | Visualization script for MPI output |

## Compilation

```bash
# Set MPI path
export PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/bin:$PATH
export LD_LIBRARY_PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/lib:$LD_LIBRARY_PATH

# OpenMP version
gcc -O3 -fopenmp -march=native advection_omp.c -o advection_omp -lm

# MPI version
mpicc -O3 -march=native advection_mpi.c -o advection_mpi -lm

# Hybrid version
mpicc -O3 -fopenmp -march=native advection_hybrid.c -o advection_hybrid -lm
```

## Running

### Interactive (for testing)
```bash
# OpenMP
export OMP_NUM_THREADS=4
./advection_omp 4000 1 1

# MPI
mpirun -np 4 ./advection_mpi

# Hybrid
export OMP_NUM_THREADS=16
mpirun -np 4 -bind-to none ./advection_hybrid
```

### Batch Submission (Midway3)
```bash
sbatch run_omp_benchmark.sbatch    # OpenMP benchmarks
sbatch run_mpi_benchmark.sbatch         # MPI benchmarks
sbatch run_hybrid_benchmark.sbatch      # Hybrid benchmarks
```

## Simulation Parameters

| Parameter | Value |
|-----------|-------|
| Grid Size (N) | 4000 x 4000 |
| Domain | [-0.5, 0.5] x [-0.5, 0.5] |
| Final Time | 1.0 s |
| Time Step (dt) | 1.25 × 10⁻⁴ |
| Velocity | u = √2·y, v = -√2·x (rotational) |
| Boundary | Periodic |
| Initial Condition | Rectangle: C=1 for y ∈ [-0.1, 0.1], else C=0 |

## Output

The solver prints:
- Grid size and parameters
- Total execution time (seconds)
- Grind rate (×10⁹ cells/sec)

Visualization snapshots can be generated at t=0.0, t=0.5, and t=1.0 by uncommenting the I/O sections in the source code.

## Performance Results

See `HW1_Final_A_Singhania.pdf` for detailed performance analysis including:
- Strong scaling analysis
- Comparison of parallelization strategies
- Grind rates and speedup calculations
