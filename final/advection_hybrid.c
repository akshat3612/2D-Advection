#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <mpi.h>
#include <omp.h>

void gaussian_initialization(int x_size, int y_size, double C_n[y_size+2][x_size+2],int x_start, int x_end, int y_start, int y_end, double L, double dx){

    // Since x_0 and y_O are 0.0 and 0.0 respectively due to them being at the centre
    // Grid points starting from -L/2 to L/2 on x and -0.1 to 0.1 on y axis.
    // dx = dy
    for(int i = y_start; i <= y_end; i++){
        double y_i = -(L / 2) + (i-1) * dx ;
        int local_i = i - y_start + 1;
        for(int j = x_start; j <= x_end; j++){
            // double x_j = -(L / 2) + (j-1) * dx ;
            int local_j = j - x_start + 1;
            if(y_i > -0.1 && y_i < 0.1){
                C_n[local_i][local_j] = 1.0;
            }
            else{
                C_n[local_i][local_j] = 0.0;
            }
        }
    }
}

void update_ghost(int y_size, int x_size, double C_n[y_size+2][x_size+2],int mype,int nprocs, MPI_Status stat){

    int len = sqrt(nprocs);
    int mult = (int)(mype/len);

    int north = (mype - len + nprocs) % nprocs;
    int south = (mype + len + nprocs) % nprocs;
    int west = ((mype - 1 + len) % len) + len*mult;
    int east = ((mype + 1 + len) % len) + len*mult;

    double *left_border = malloc((y_size+2) * sizeof(double));     // y_size
    double *right_border = malloc((y_size+2) * sizeof(double));    // y_size

    double *recv_left_border = malloc((y_size+2) * sizeof(double));   // y_size
    double *recv_right_border = malloc((y_size+2) * sizeof(double));  // y_size

    for(int i = 0; i <= y_size+1; i++){
        left_border[i] = C_n[i][1];
        right_border[i] = C_n[i][x_size];
    }

    int TAG_TOP = 0;
    int TAG_BOTTOM = 1;
    int TAG_LEFT = 2;
    int TAG_RIGHT = 3;

    //Top Row
    MPI_Sendrecv(&C_n[1][1], x_size, MPI_DOUBLE, north, TAG_TOP,
                 &C_n[y_size+1][1], x_size, MPI_DOUBLE, south, TAG_TOP, MPI_COMM_WORLD, &stat);

    //Bottom Row
    MPI_Sendrecv(&C_n[y_size][1], x_size, MPI_DOUBLE, south, TAG_BOTTOM,
                 &C_n[0][1], x_size, MPI_DOUBLE, north, TAG_BOTTOM, MPI_COMM_WORLD, &stat);

    // Left Border
    MPI_Sendrecv(left_border, y_size+2, MPI_DOUBLE, west, TAG_LEFT,
                recv_right_border, y_size+2, MPI_DOUBLE, east, TAG_LEFT, MPI_COMM_WORLD, &stat);
                
    // Right Border
    MPI_Sendrecv(right_border, y_size+2, MPI_DOUBLE, east, TAG_RIGHT,
                recv_left_border, y_size+2, MPI_DOUBLE, west, TAG_RIGHT, MPI_COMM_WORLD, &stat);   
    
    //Left and Right Border Ghost Cell Update
    for(int i = 0; i <= y_size+1; i++){
        C_n[i][0] = recv_left_border[i];
        C_n[i][x_size+1] = recv_right_border[i];
    }

    free(recv_left_border);
    free(recv_right_border);
    free(left_border);
    free(right_border);
}

void lax_solver(int x_start, int x_end, int y_start, int y_end, int size, int nThreads,int mype, int nproc, MPI_Status stat){
    
    int x_size = x_end - x_start + 1;
    int y_size = y_end - y_start + 1;

    int N = 4000;
    double L = 1;
    double T = 1;

    double dx = L/(N-1);
    double dt = 0.0001;
    int NT = (int)(T / dt);

    if( dt > dx){
        fprintf(stderr, "Please check the input parameters and try again\n");
        return;
    }

    // check the initial Computed Values
    if (mype == 0) {
        printf("Lax Solver with %i Cores \n",nThreads);
        printf("N x N = %i * %i\n", N, N);
        printf("dx = %f \n",dx);
        printf("dt = %f \n",dt);
        printf("NT = %d \n",NT);
        printf("nl x nl = %i * %i\n=", size, size);
    }

    // Initialize (N+2)*(N+2) grid for C(n) and C(n+1) for ghost cells
    double (*C_n)[x_size+2] = malloc((y_size+2) * (x_size+2) * sizeof(double)); 
    double (*C_n1)[x_size+2] = malloc((y_size+2) * (x_size+2) * sizeof(double));

    // Initialize C(n) for all i,j as a Gaussian 
    gaussian_initialization(x_size,y_size,C_n,x_start,x_end,y_start,y_end,L,dx);

    // Set the Initial Velocities as u = root(2)*y and v = -root(2)*x
    double *U_n = malloc((y_size+1) * sizeof(double));
    for(int i = y_start; i <= y_end; i++){
        int local_i = i - y_start + 1;
        double y_i = -(L / 2) + (i-1) * dx ;
        U_n[local_i] = sqrt(2) * y_i;
    }
    double *V_n = malloc((x_size+1) * sizeof(double));
    for(int j = x_start; j <= x_end; j++){
        int local_j = j - x_start + 1;
        double x_j = -(L / 2) + (j-1) * dx ;
        V_n[local_j] = - sqrt(2) * x_j;
    }

    double rightCoeff = dt / (2 * dx);
    int counter = 1;
    // double start_omp = omp_get_wtime();
    double start_time = MPI_Wtime();
    for(int n = 0; n < NT; n++){
        update_ghost(y_size, x_size, C_n, mype, nproc, stat);
        #pragma omp parallel for schedule(static) num_threads(nThreads), default(none), shared(C_n,C_n1,V_n,U_n,N,rightCoeff,y_start,y_end,x_start,x_end)
        for(int i = y_start; i <= y_end; i++){

            int local_i = i - y_start + 1;

            double *restrict out = C_n1[local_i];
            double *restrict curr = C_n[local_i];
            double *restrict up = C_n[local_i-1];
            double *restrict down = C_n[local_i+1];

            double u = U_n[local_i];
            // double *restrict vn = U_n;

            for(int j = x_start; j <= x_end; j++){

                int local_j = j - x_start + 1;
                double v = V_n[local_j];

                double left_term = up[local_j] + down[local_j] + curr[local_j-1] + curr[local_j+1];
                
                double right_term1 = v * (down[local_j] - up[local_j]) ;
                double right_term2 = u * (curr[local_j+1] - curr[local_j-1]) ;
                double right_term_total = rightCoeff * (right_term1 + right_term2) ;

                out[local_j] = left_term * 0.25 - right_term_total;
            }
        }
        
        // Output the values
        // if(n == 0 || n == NT/2 || n == (NT-1)){
        //     char file[50];
        //     if(n == 0)sprintf(file,"%ix%i/initial_rank%i.bin", N, N, mype);
        //     if(n == NT/2)sprintf(file,"%ix%i/half_rank%i.bin", N, N, mype);
        //     if(n ==(NT-1))sprintf(file,"%ix%i/final_rank%i.bin", N, N, mype);
        //     // printf("%s \n",file);
        //     FILE *datafile = fopen(file,"wb");
        //     if(datafile == NULL) {
        //         fprintf(stderr, "Error: Could not open file %s\n", file);
        //         fprintf(stderr, "Make sure directory %ix%i/ exists!\n", N, N);
        //         MPI_Abort(MPI_COMM_WORLD, 1);
        //     }
        //     for (int i = 1; i <= y_size; i++) {
        //         fwrite(&C_n1[i][1], sizeof(double), x_size, datafile);
        //     }
        //     fclose(datafile);
        // }

        // Set C_n = C_n1 for all i,j
        // Done by swapping pointers to optimize
        double (*temp)[x_size+2] = C_n;
        C_n = C_n1;
        C_n1 = temp;
    }
    double end_time = MPI_Wtime();
    double total_time = end_time - start_time;

    double max_total_time;

    // Find the maximum time across all processes
    MPI_Reduce(&total_time, &max_total_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    // Only rank 0 prints the final result
    if (mype == 0) {
        printf("Total execution time: %f seconds\n", max_total_time);
        double grind_Rate = (double) N * N * NT / (max_total_time * 1000000000) ;
        printf("Grind Rate: %f x 10^9 [cells/sec]\n", grind_Rate);
        printf("\n");
    }

    // const double tElapsed = (omp_get_wtime() - start_omp) ;
    // printf("Total Time Taken: %f seconds\n", tElapsed);
    
    // double grind_Rate = (double) N * N * NT / (tElapsed * 1000000000) ;
    // printf("Grind Rate: %f x 10^9 [cells/sec]\n", grind_Rate);
    // printf("\n");
    // free memory
    free(C_n);
    free(C_n1);
    free(V_n);
    free(U_n);
}

int main(int argc, char** argv) {

    int nThreads = 16; 
    int N = 4000;
    int mype;
    int nprocs;
    MPI_Status stat;   /* used as error code for MPI calls */

    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    // Get the rank (unique identifier) of the current process
    MPI_Comm_rank(MPI_COMM_WORLD, &mype);

    // printf("Hello world from process %d of %d\n", mype, nprocs);
    // Print a message from each process

    // if N == 1  // 1x1
    // if N == 2  // 2x1

    // if N == 4  // 2x2
    // if N == 9  // 3x3
    // if N == 16 // 4x4

    // if(nprocs >=4){
        int square_length = nprocs / sqrt(nprocs);
        int nl = (N / nprocs ) * square_length; // 2D Sqaure grid

        int x_start = nl * (mype%square_length) + 1;
        int x_end =  nl * ((mype%square_length)+1) ;

        if(mype%square_length == (nprocs-1)%square_length && x_end < N){
            x_end = N;// Handle uneven division for the end
        }

        int y_start = nl * (int)(mype/square_length) + 1;
        int y_end =  nl * ((int)(mype/square_length) + 1) ;

        if(mype >= (nprocs-square_length) && y_end < N){
            y_end = N; // Handle uneven division for the end
        }

        // printf("SquareLength: %i\n",square_length);
        // printf("Proc, x_start, x_end, y_start, y_end \n");
        // printf("%i  %i  %i  %i  %i\n", mype, x_start, x_end, y_start, y_end);

    int len = sqrt(nprocs);
    int mult = (int)(mype/len);

    int north = (mype - len + nprocs) % nprocs;
    int south = (mype + len + nprocs) % nprocs;
    int west = ((mype - 1 + len) % len) + len*mult;
    int east = ((mype + 1 + len) % len) + len*mult;
    
    // printf("Proc, North, South, West, East \n");
    // printf("%i      %i      %i      %i      %i\n", mype, north, south, west, east);
    lax_solver(x_start,x_end,y_start,y_end,nl,nThreads,mype,nprocs,stat);

    // Finalize the MPI environment
    MPI_Finalize();
    return 0;

}
