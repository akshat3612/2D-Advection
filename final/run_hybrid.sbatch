#!/bin/bash
#SBATCH --mail-user=singhania@rcc.uchicago.edu
#SBATCH --mail-type=ALL
#SBATCH --job-name=lax_hybrid
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1_final
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=16
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=16
#SBATCH --time=10:00

export OMP_NUM_THREADS=16

echo "=== Hybrid MPI+OpenMP N=4000 ==="
echo "Nodes: 16, MPI Ranks: 16 (1 per node), Threads per rank: 16"

mpirun -np 16 --map-by node:PE=16 --bind-to core ./advection_hybrid

echo "Done!"