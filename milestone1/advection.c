#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "timer.h"

void gaussian_initialization(double **C_n, int n, double L, double dx){
    // Given the initial condition
    double sigma2 = (1.0 / 200.0);

    // Since x_0 and y_O are 0.0 and 0.0 respectively due to them being at the centre
    // Grid points starting from -L/2 to L/2 vboth on x and y axis.
    // dx = dy
    for(int i = 0; i < n; i++){
        double x_i = -(L / 2) + i * dx ;
        for(int j = 0; j < n; j++){
            double y_j = -(L / 2) + j * dx ;
            double val = exp(- (x_i * x_i)/(2*sigma2) - (y_j * y_j)/(2*sigma2) );
            C_n[i][j] = val;
        }
    }
}

int main(int argc, char** argv) {

    if (argc < 6) {
        fprintf(stderr, "Usage: ./advection N L T u v \n");
        return 1;
    }

    int N = atoi(argv[1]);
    double L = atof(argv[2]);
    double T = atof(argv[3]);
    double u = atof(argv[4]);
    double v = atof(argv[5]);

    // Initialize N*N grid for C(n) and C(n+1)
    double **C_n = malloc(N * sizeof(double *)); 
    double **C_n1 = malloc(N * sizeof(double *)); 

    for(int i = 0; i < N; i++){
        C_n[i] = malloc(N * sizeof(double));
        C_n1[i] = malloc(N * sizeof(double));
    }

    double dx = L/(N-1);
    double inv_dist = 1.0 / sqrt((u*u + v*v));
    double dt = 0.25 * (dx * inv_dist);
    int NT = (int)(T / dt);

    if( dt > (dx * inv_dist) ){
        fprintf(stderr, "Please check the input parameters and try again\n");
        return 1;
    }

    // check the initial Computed Values
    printf("N x N = %i * %i\n", N, N);
    printf("dx = %f \n",dx);
    printf("dt = %f \n",dt);
    printf("NT = %d \n",NT);
    printf("invDist = %f \n",inv_dist);

    // Initialize C(n) for all i,j as a Gaussian 
    gaussian_initialization(C_n,N,L,dx);
    int counter = 1;
    StartTimer();
    for(int n = 0; n < NT; n++){
        for(int i = 0; i < N; i++){
            // Periodic Wrap-Around
            int i_minus_1 = i-1 < 0 ? N-1 : i-1; 
            int i_plus_1 = i+1 >= N ? 0 : i+1;
            for(int j = 0; j < N; j++){
                // Periodic Wrap-Around
                int j_minus_1 = (j > 0) ? (j - 1): (N - 1);
                int j_plus_1 = (j < (N-1)) ? (j + 1): 0;
                
                double left_term = C_n[i_minus_1][j] + C_n[i_plus_1][j] + C_n[i][j_minus_1] + C_n[i][j_plus_1];
                
                double right_term1 = u * (C_n[i_plus_1][j] - C_n[i_minus_1][j]) ;
                double right_term2 = v * (C_n[i][j_plus_1] - C_n[i][j_minus_1]) ;
                double right_term_total = dt * (right_term1 + right_term2) / (2 * dx);

                C_n1[i][j] = left_term/4 - right_term_total;
            }
        }
        // Output the values
        // if(n == 0 || n == NT/2 || n == (NT-1)){
        //     char file[50]; 
        //     sprintf(file,"%ix%i/valueStep%04d.bin", N, N, counter++);
        //     // printf("%s \n",file);
        //     FILE *datafile = fopen(file,"wb");
        //     for (int i = 0; i < N; i++) {
        //         fwrite(C_n1[i], sizeof(double), N, datafile);
        //     }
        //     fclose(datafile);
        // }

        // Set C_n = C_n1 for all i,j
        // Done by swapping pointers to optimize
        double **temp = C_n;
        C_n = C_n1;
        C_n1 = temp;
    }

    const double tElapsed = GetTimer() / 1000;
    printf("Total Time Taken: %f seconds\n", tElapsed);
    
    double grind_Rate = (double) N * N * NT / (tElapsed * 1000000) ;
    printf("Grind Rate: %f x 10^6 [cells/sec]\n", grind_Rate);

    // free memory
    for(int i = 0; i < N; i++){
        free(C_n[i]);
        free(C_n1[i]);
    }
    free(C_n);
    free(C_n1);

}
