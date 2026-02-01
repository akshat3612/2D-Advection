#!/bin/bash
#SBATCH --mail-user=singhania@rcc.uchicago.edu
#SBATCH --mail-type=ALL
#SBATCH --job-name=lax_serial
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1_final
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=1
#SBATCH --time=10:00

echo "=== Serial Lax N=4000 ==="
echo "Nodes: 1, Cores: 1, Threads: 1"

./advection_omp 4000 1 1 1

echo "Done!"