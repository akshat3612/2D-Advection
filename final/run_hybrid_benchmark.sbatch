#!/bin/bash
#SBATCH --job-name=hybrid_benchmark
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1_final
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=16
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=16
#SBATCH --time=30:00

# Set path to MPI
export PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/bin:$PATH
export LD_LIBRARY_PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/lib:$LD_LIBRARY_PATH

export OMP_NUM_THREADS=16
export OMP_PROC_BIND=true
export OMP_PLACES=cores

echo "=== Hybrid Benchmarks ==="

# 1 node, 1 rank, 16 threads
echo "Hybrid: 1 node, 16 threads/node"
mpirun -np 1 -bind-to none ./advection_hybrid

# 2 nodes, 2 ranks, 16 threads each
echo "Hybrid: 2 nodes, 2x1 grid, 16 threads/node"
mpirun -np 2 -bind-to none ./advection_hybrid

# 4 nodes, 4 ranks, 16 threads each
echo "Hybrid: 4 nodes, 2x2 grid, 16 threads/node"
mpirun -np 4 -bind-to none ./advection_hybrid

# 9 nodes, 9 ranks, 16 threads each
echo "Hybrid: 9 nodes, 3x3 grid, 16 threads/node"
mpirun -np 9 -bind-to none ./advection_hybrid

# 16 nodes, 16 ranks, 16 threads each
echo "Hybrid: 16 nodes, 4x4 grid, 16 threads/node"
mpirun -np 16 -bind-to none ./advection_hybrid

echo "Hybrid benchmarks complete!"