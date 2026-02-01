#!/bin/bash
#SBATCH --mail-user=singhania@rcc.uchicago.edu
#SBATCH --mail-type=ALL
#SBATCH --job-name=lax_mpi
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1_final
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=4
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=1
#SBATCH --time=10:00

echo "=== Distributed Memory Parallel (MPI) N=4000 ==="
echo "Nodes: 4, MPI Ranks: 4 (1 per node)"

mpirun -np 4 ./advection_mpi

echo "Done!"