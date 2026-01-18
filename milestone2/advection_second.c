#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <omp.h>

void gaussian_initialization(int n, double C_n[n+4][n+4], double L, double dx){

    // Since x_0 and y_O are 0.0 and 0.0 respectively due to them being at the centre
    // Grid points starting from -L/2 to L/2 vboth on x and y axis.
    // dx = dy
    for(int i = 2; i <= n+1; i++){
        double x_i = -(L / 2) + (i-2) * dx ;
        for(int j = 2; j <= n+1; j++){
            double y_j = -(L / 2) + (j-2) * dx ;
            double val = exp(-100 * ((x_i * x_i) + (y_j * y_j) ));
            C_n[i][j] = val;
        }
    }
}

void update_ghost(int N, double C_n[N+4][N+4]){

    //Left and Right Border Ghost Cell
    for(int i = 0; i <= N+3; i++){
        C_n[i][0] = C_n[i][N];
        C_n[i][1] = C_n[i][N+1];
        C_n[i][N+2] = C_n[i][2];
        C_n[i][N+3] = C_n[i][3];
    }
    //Top and Bottom Border Ghost Cell
    for(int j = 0; j <= N+3; j++){
        C_n[0][j] = C_n[N][j];
        C_n[1][j] = C_n[N+1][j];
        C_n[N+2][j] = C_n[2][j];
        C_n[N+3][j] = C_n[3][j];
    }
}

void second_order_upwind(int N, double L, double T, double u, double v, int nThreads){
    double dx = L/(N-1);
    double inv_dist = 1.0 / sqrt((u*u + v*v));
    double dt = 0.05 * (dx * inv_dist);
    int NT = (int)(T / dt);

    if( dt > (dx * inv_dist / sqrt(2)) ){
        fprintf(stderr, "Please check the input parameters and try again\n");
    }

    // check the initial Computed Values
    printf("Second Order Upwind Scheme with %i Cores \n",nThreads);
    printf("N x N = %i * %i\n", N, N);
    printf("dx = %f \n",dx);
    printf("dt = %f \n",dt);
    printf("NT = %d \n",NT);
    printf("invDist = %f \n",inv_dist);

    // Initialize (N+4)*(N+4) grid for C(n) and C(n+1) for ghost cells
    double (*C_n)[N+4] = malloc((N+4) * (N+4) * sizeof(double)); 
    double (*C_n1)[N+4] = malloc((N+4) * (N+4) * sizeof(double)); 

    // Initialize C(n) for all i,j as a Gaussian 
    gaussian_initialization(N,C_n,L,dx);
    double rightCoeff = dt / (2 * dx);
    int counter = 1;
    double start_omp = omp_get_wtime();
    for(int n = 0; n < NT; n++){
        update_ghost(N, C_n);
        #pragma omp parallel for schedule(static) num_threads(nThreads), default(none), shared(C_n,C_n1,N,u,v,rightCoeff)
        for(int i = 2; i <= N+1; i++){

            double *restrict out = C_n1[i];
            double *restrict curr = C_n[i];
            double *restrict up = C_n[i-1];
            double *restrict up2 = C_n[i-2];
            double *restrict down = C_n[i+1];
            double *restrict down2 = C_n[i+2];

            if( u > 0 && v > 0){
                for(int j = 2; j <= N+1; j++){
                    double right_term1 = u * (3*curr[j] - 4*up[j] + up2[j]) ;
                    double right_term2 = v * (3*curr[j] - 4*curr[j-1] + curr[j-2]) ;
                    double right_term_total = rightCoeff * (right_term1 + right_term2);
                    out[j] = curr[j] - right_term_total;
                }
            }

            else if( u < 0 && v > 0){
                for(int j = 2; j <= N+1; j++){
                    double right_term1 = u * (-down2[j] + 4*down[j] -3*curr[j]) ;
                    double right_term2 = v * (3*curr[j] - 4*curr[j-1] + curr[j-2]) ;
                    double right_term_total = rightCoeff * (right_term1 + right_term2);
                    out[j] = curr[j] - right_term_total;
                }
            }

            else if( u < 0 && v < 0){
                for(int j = 2; j <= N+1; j++){
                    double right_term1 = u * (-down2[j] + 4*down[j] -3*curr[j]) ;
                    double right_term2 = v * (-curr[j+2] + 4*curr[j+1] - 3*curr[j]) ;
                    double right_term_total = rightCoeff * (right_term1 + right_term2);
                    out[j] = curr[j] - right_term_total;
                }
            }

            else if( u > 0 && v < 0){
                for(int j = 2; j <= N+1; j++){
                    double right_term1 = u * (3*curr[j] - 4*up[j] + up2[j]) ;
                    double right_term2 = v * (-curr[j+2] + 4*curr[j+1] - 3*curr[j]) ;
                    double right_term_total = rightCoeff * (right_term1 + right_term2);
                    out[j] = curr[j] - right_term_total;
                }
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
        //     for (int i = 2; i <= N+1; i++) {
        //         fwrite(C_n1[i], sizeof(double), N, datafile);
        //     }
        //     fclose(datafile);
        // }
        // Set C_n = C_n1 for all i,j
        // Done by swapping pointers to optimize
        double (*temp)[N+4] = C_n;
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
}

int main(int argc, char** argv) {

    if (argc < 6) {
        fprintf(stderr, "Usage: ./advection N L T u v nThreads\n");
        return 1;
    }

    int nThreads = 4; 
    int method = 1;
    int N = atoi(argv[1]);
    double L = atof(argv[2]);
    double T = atof(argv[3]);
    double u = atof(argv[4]);
    double v = atof(argv[5]);
    if (argc > 6)nThreads = atoi(argv[6]);

    second_order_upwind(N,L,T,u,v,nThreads);

}
