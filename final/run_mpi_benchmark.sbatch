#!/bin/bash
#SBATCH --job-name=mpi_benchmark
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1_final
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=16
#SBATCH --ntasks-per-node=1
#SBATCH --time=30:00

# Set path to MPI
export PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/bin:$PATH
export LD_LIBRARY_PATH=/software/mpich-4.1.2-el8-x86_64+gcc-12.2.0/lib:$LD_LIBRARY_PATH

echo "=== MPI-Only Benchmarks ==="

# 1 rank
echo "MPI: 1 rank"
mpirun -np 1 ./advection_mpi

# 2 ranks
echo "MPI: 2 ranks"
mpirun -np 2 ./advection_mpi

# 4 ranks
echo "MPI: 4 ranks"
mpirun -np 4 ./advection_mpi

# 9 ranks
echo "MPI: 9 ranks"
mpirun -np 9 ./advection_mpi

# 16 ranks
echo "MPI: 16 ranks"
mpirun -np 16 ./advection_mpi

echo "MPI benchmarks complete!"