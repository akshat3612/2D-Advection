# ============================================================================
# Makefile for Advection Solver Project
# ============================================================================

# Compilers
CC       = gcc
MPICC    = mpicc

# Flags
CFLAGS   = -O3 -march=native -lm
OMPFLAGS = -fopenmp

# Executables
BIN_OMP    = advection_omp
BIN_MPI    = advection_mpi
BIN_HYBRID = advection_hybrid

# ============================================================================
# Build Targets
# ============================================================================

all: omp mpi hybrid

omp: advection_omp.c
	$(CC) $(CFLAGS) $(OMPFLAGS) -o $(BIN_OMP) advection_omp.c

mpi: advection_mpi.c
	$(MPICC) $(CFLAGS) -o $(BIN_MPI) advection_mpi.c

hybrid: advection_hybrid.c
	$(MPICC) $(CFLAGS) $(OMPFLAGS) -o $(BIN_HYBRID) advection_hybrid.c

# ============================================================================
# Run Targets
# ============================================================================

run_omp: omp
	OMP_NUM_THREADS=4 ./$(BIN_OMP) 4000 1 1 4

run_mpi: mpi
	mpirun -np 4 ./$(BIN_MPI)

run_hybrid: hybrid
	OMP_NUM_THREADS=16 mpirun -np 4 ./$(BIN_HYBRID)

# ============================================================================
# Clean
# ============================================================================

clean:
	rm -f $(BIN_OMP) $(BIN_MPI) $(BIN_HYBRID)

cleandata:
	rm -rf 4000x4000/*.bin *.png

cleanall: clean cleandata

# ============================================================================
# Utilities
# ============================================================================

dirs:
	mkdir -p 4000x4000 out

.PHONY: all omp mpi hybrid run_omp run_mpi run_hybrid clean cleandata cleanall dirs 