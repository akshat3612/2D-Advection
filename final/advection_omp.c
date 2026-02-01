#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <omp.h>

void gaussian_initialization(int n, double C_n[n+2][n+2], double L, double dx){

    // Since x_0 and y_O are 0.0 and 0.0 respectively due to them being at the centre
    // Grid points starting from -L/2 to L/2 on x and -0.1 to 0.1 on y axis.
    // dx = dy
    for(int i = 1; i <= n; i++){
        double y_i = -(L / 2) + (i-1) * dx;
        for(int j = 1; j <= n; j++){
            double x_j = -(L / 2) + (j-1) * dx;
            if(y_i > -0.1 && y_i < 0.1){
                C_n[i][j] = 1.0;
            }
            else{
                C_n[i][j] = 0.0;
            }
        }
    }
}

void update_ghost(int N, double C_n[N+2][N+2]){

    //Left and Right Border Ghost Cell
    for(int i = 0; i <= N+1; i++){
        C_n[i][0] = C_n[i][N];
        C_n[i][N+1] = C_n[i][1];
    }
    //Top and Bottom Border Ghost Cell
    for(int j = 0; j <= N+1; j++){
        C_n[0][j] = C_n[N][j];
        C_n[N+1][j] = C_n[1][j];
    }
}

void lax_solver(int N, double L, double T, int nThreads){
    double dx = L/(N-1);
    double dt = 0.0001;
    int NT = (int)(T / dt);

    if( dt > dx){
        fprintf(stderr, "Please check the input parameters and try again\n");
        return;
    }

    // check the initial Computed Values
    printf("Lax Solver with %i Cores \n",nThreads);
    printf("N x N = %i * %i\n", N, N);
    printf("dx = %f \n",dx);
    printf("dt = %f \n",dt);
    printf("NT = %d \n",NT);

    // Initialize (N+2)*(N+2) grid for C(n) and C(n+1) for ghost cells
    double (*C_n)[N+2] = malloc((N+2) * (N+2) * sizeof(double)); 
    double (*C_n1)[N+2] = malloc((N+2) * (N+2) * sizeof(double));

    // Initialize C(n) for all i,j as a Gaussian 
    gaussian_initialization(N,C_n,L,dx);

    // Set the Initial Velocities as u = root(2)*y and v = -root(2)*x
    double *U = malloc((N+1) * sizeof(double));
    for(int i = 1; i <= N; i++){
        double y_i = -(L / 2) + (i-1) * dx;
        U[i] = sqrt(2) * y_i;  
    }
    double *V = malloc((N+1) * sizeof(double));
    for(int j = 1; j <= N; j++){
        double x_j = -(L / 2) + (j-1) * dx;
        V[j] = -sqrt(2) * x_j;  // v = -√2 * x
    }

    double rightCoeff = dt / (2 * dx);
    double start_omp = omp_get_wtime();
    for(int n = 0; n < NT; n++){
        update_ghost(N, C_n);
        #pragma omp parallel for schedule(static) num_threads(nThreads), default(none), shared(C_n,C_n1,V,U,N,rightCoeff)
        for(int i = 1; i <= N; i++){

            double *restrict out = C_n1[i];
            double *restrict curr = C_n[i];
            double *restrict up = C_n[i-1];
            double *restrict down = C_n[i+1];
            
            double u = U[i];
            // double *restrict vn = V_n[1];

            for(int j = 1; j <= N; j++){

                double v = V[j];

                double left_term = up[j] + down[j] + curr[j-1] + curr[j+1];
                
                double right_term1 = v * (down[j] - up[j]) ;
                double right_term2 = u * (curr[j+1] - curr[j-1]) ;
                double right_term_total = rightCoeff * (right_term1 + right_term2) ;

                out[j] = left_term * 0.25 - right_term_total;
            }
        }
        
        // Output the values
        // if(n == 0 || n == NT/2 || n == (NT-1)){
        //     char file[50];
        //     if(n == 0)sprintf(file,"%ix%i/initial.bin", N, N);
        //     if(n == NT/2)sprintf(file,"%ix%i/half.bin", N, N);
        //     if(n ==(NT-1))sprintf(file,"%ix%i/final.bin", N, N);
        //     // printf("%s \n",file);
        //     FILE *datafile = fopen(file,"wb");
        //     for (int i = 1; i <= N; i++) {
        //         fwrite(C_n1[i], sizeof(double), N, datafile);
        //     }
        //     fclose(datafile);
        // }
        
        // Set C_n = C_n1 for all i,j
        // Done by swapping pointers to optimize
        double (*temp)[N+2] = C_n;
        C_n = C_n1;
        C_n1 = temp;
    }

    const double tElapsed = (omp_get_wtime() - start_omp) ;
    printf("Total Time Taken: %f seconds\n", tElapsed);
    
    double grind_Rate = (double) N * N * NT / (tElapsed * 1000000000) ;
    printf("Grind Rate: %f x 10^9 [cells/sec]\n", grind_Rate);
    printf("\n");
    // free memory
    free(C_n);
    free(C_n1);
    free(V);
    free(U);
}

int main(int argc, char** argv) {

    if (argc < 4) {
        fprintf(stderr, "Usage: ./advection N L T nThreads\n");
        return 1;
    }

    int nThreads = 4; 
    int method = 1;
    int N = atoi(argv[1]);
    double L = atof(argv[2]);
    double T = atof(argv[3]);
    if (argc > 4)nThreads = atoi(argv[4]);

    lax_solver(N,L,T,nThreads);

}
