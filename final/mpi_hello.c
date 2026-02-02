#include <stdio.h>
#include <mpi.h>
#include <assert.h>

int main(int argc, char** argv) {
    int mype;
    int nprocs;
    MPI_Status stat;   /* used as error code for MPI calls */

    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    // Get the rank (unique identifier) of the current process
    MPI_Comm_rank(MPI_COMM_WORLD, &mype);

    printf("Hello world from process %d of %d\n", mype, nprocs);
    int n = 100;
    // Print a message from each process
    // int *arr = malloc(n * sizeof(int));

    int nl = n / nprocs;
    int start = nl * mype + 1;
    int end =  nl * (mype+1) ;

    long lsum = 0;

    for(int i = start; i <= end; i++){
        lsum += (long)i;
    }

    if(mype == nprocs - 1 && end < n){
        for(int i = end+1; i <= n; i++){
            lsum += (long)i;
        }
    }

    long gsum = 0;

    if(mype == 0){
        gsum += lsum;
        printf("0: %li \n",lsum);
        for(int i = 1; i < nprocs; i++){
            MPI_Recv(&lsum, 1, MPI_LONG, i, MPI_ANY_TAG, MPI_COMM_WORLD, &stat);
            printf("%i: %li \n",i,lsum);
            gsum += lsum;
        }
    }
    else{
        MPI_Send(&lsum, 1, MPI_LONG, 0, MPI_ANY_TAG, MPI_COMM_WORLD);
    }

    if(mype == 0){
        printf("Total sum is : %li \n", gsum);
    }
    // Finalize the MPI environment
    MPI_Finalize();

    return 0;
}
