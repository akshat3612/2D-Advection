#!/bin/bash
#SBATCH --job-name=hybrid_benchmark
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --cpus-per-task=16
#SBATCH --time=30:00

module purge
module load gcc
module load openmpi

export OMP_NUM_THREADS=16
export OMP_PROC_BIND=true
export OMP_PLACES=cores

echo "=== Hybrid Benchmarks ==="

# 1 node, 1 rank, 16 threads
echo "Hybrid: 1 node, 16 threads/node"
srun --nodes=1 --ntasks=1 --cpus-per-task=16 ./advection_hybrid

# 2 nodes, 2 ranks, 16 threads each
echo "Hybrid: 2 nodes, 2x1 grid, 16 threads/node"
srun --nodes=2 --ntasks=2 --cpus-per-task=16 ./advection_hybrid

# 4 nodes, 4 ranks, 16 threads each
echo "Hybrid: 4 nodes, 2x2 grid, 16 threads/node"
srun --nodes=4 --ntasks=4 --cpus-per-task=16 ./advection_hybrid

# 9 nodes, 9 ranks, 16 threads each
echo "Hybrid: 9 nodes, 3x3 grid, 16 threads/node"
srun --nodes=9 --ntasks=9 --cpus-per-task=16 ./advection_hybrid

# 16 nodes, 16 ranks, 16 threads each
echo "Hybrid: 16 nodes, 4x4 grid, 16 threads/node"
srun --nodes=16 --ntasks=16 --cpus-per-task=16 ./advection_hybrid

echo "Hybrid benchmarks complete!"