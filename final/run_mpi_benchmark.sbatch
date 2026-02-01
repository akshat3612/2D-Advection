#!/bin/bash
#SBATCH --job-name=mpi_benchmark
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --time=30:00

module purge
module load openmpi

echo "=== MPI-Only Benchmarks ==="

# 1 node, 1 rank
echo "MPI: 1 node, 1x1 grid"
srun --nodes=1 --ntasks=1 ./advection_mpi

# 2 nodes, 2 ranks (2x1 grid)
echo "MPI: 2 nodes, 2x1 grid"
srun --nodes=2 --ntasks=2 ./advection_mpi

# 4 nodes, 4 ranks (2x2 grid)
echo "MPI: 4 nodes, 2x2 grid"
srun --nodes=4 --ntasks=4 ./advection_mpi

# 9 nodes, 9 ranks (3x3 grid)
echo "MPI: 9 nodes, 3x3 grid"
srun --nodes=9 --ntasks=9 ./advection_mpi

# 16 nodes, 16 ranks (4x4 grid)
echo "MPI: 16 nodes, 4x4 grid"
srun --nodes=16 --ntasks=16 ./advection_mpi

echo "MPI benchmarks complete!"