#!/bin/bash
#SBATCH --job-name=omp_benchmark
#SBATCH --output=/home/singhania/hpc/project1_final/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1_final/out/%j.%N.stderr
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --time=30:00

module purge
module load gcc

export OMP_PROC_BIND=true
export OMP_PLACES=cores

echo "=== OpenMP-Only Benchmarks ==="

for threads in 1 2 4 9 16; do
    echo "OpenMP: $threads threads"
    export OMP_NUM_THREADS=$threads
    ./advection_omp
done

echo "OpenMP benchmarks complete!"