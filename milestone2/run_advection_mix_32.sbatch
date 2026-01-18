#!/bin/bash
#
#SBATCH --mail-user=singhania@rcc.uchicago.edu
#SBATCH --mail-type=ALL
#SBATCH --job-name=hpc_advection_project1_project1_milestone2
#SBATCH --output=/home/singhania/hpc/project1/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=32
#SBATCH --threads-per-core=1
#SBATCH --time=240:00

echo "Running LAX 3200x3200..."
./advection_lax 3200 1 1 1 1 32

echo "Running First order 3200x3200..."
./advection_first 3200 1 1 1 1 32

echo "Running 3200x3200..."
./advection_second 3200 1 1 1 1 32

echo "Done!"
