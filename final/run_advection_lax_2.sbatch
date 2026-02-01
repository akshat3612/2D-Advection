#SBATCH --mail-user=singhania@rcc.uchicago.edu
#SBATCH --mail-type=ALL
#SBATCH --job-name=hpc_advection_project1_final
#SBATCH --output=/home/singhania/hpc/project1/out/%j.%N.stdout
#SBATCH --error=/home/singhania/hpc/project1/out/%j.%N.stderr
#SBATCH --chdir=/home/singhania/hpc/project1
#SBATCH --account=mpcs51087
#SBATCH --partition=caslake
#SBATCH --nodes=4
#SBATCH --ntasks-per-node=1
SBATCH --cpus-per-task=1
SBATCH --threads-per-core=1
#SBATCH --time=10:00

echo "Running 200x200..."
./advection_lax 200 1 1 1 1 2

echo "Running 800x800..."
./advection_lax 1600 1 1 1 1 2

echo "Running 3200x3200..."
./advection_lax 3200 1 1 1 1 2
echo "Done!"