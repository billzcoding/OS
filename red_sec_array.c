//Array Summation with Work-Sharing

#include <stdio.h>
#include <omp.h>

int main() {
    int A[10], B[10], C[10];
    for(int i=0; i<10; i++) { A[i]=i; B[i]=i; }

    double start = omp_get_wtime(); //
    #pragma omp parallel for // 
    for (int i = 0; i < 10; i++) {
        C[i] = A[i] + B[i];
        printf("Thread %d computed index %d\n", omp_get_thread_num(), i); // [cite: 118, 119]
    }
    double end = omp_get_wtime();

    printf("Parallel Time: %f seconds\n", end - start);
    return 0;
}




//Parallel Sum with Reduction 1 to 100000(N)
#include <stdio.h>
#include <omp.h>
#include <time.h>

int main() {
    long long sum = 0;
    int N = 1000000;

    // Sequential
    clock_t s_start = clock(); //
    for(int i=1; i<=N; i++) sum += i;
    clock_t s_end = clock();
    printf("Seq Sum: %lld, Time: %f\n", sum, (double)(s_end - s_start)/CLOCKS_PER_SEC);

    // Parallel
    sum = 0;
    double p_start = omp_get_wtime(); //
    #pragma omp parallel for reduction(+:sum) // [cite: 190, 197]
    for(int i=1; i<=N; i++) sum += i;
    double p_end = omp_get_wtime();
    
    printf("Par Sum: %lld, Time: %f\n", sum, p_end - p_start);
    return 0;
}








#include <stdio.h>
#include <omp.h>

int main() {
    int A[5] = {1, 2, 3, 4, 5};
    int B[5] = {1, 2, 3, 4, 5};
    int C[5] = {10, 2, 85, 4, 5};
    double start, end;

    // --- 1. Sequential Version ---
    // Tasks are done one after another by a single thread [cite: 301]
    start = omp_get_wtime();
    
    // Task 1: Sum
    int sum = 0;
    for(int i=0; i<5; i++) sum += A[i];
    
    // Task 2: Product
    int prod = 1;
    for(int i=0; i<5; i++) prod *= B[i];
    
    // Task 3: Max
    int max = C[0];
    for(int i=1; i<5; i++) if(C[i] > max) max = C[i];
    
    end = omp_get_wtime();
    printf("Sequential Results: Sum=%d, Prod=%d, Max=%d\n", sum, prod, max);
    printf("Sequential Time: %f\n\n", end - start);

    // --- 2. Parallel Version ---
    // Using sections to divide independent tasks among threads [cite: 124, 125]
    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp sections
        {
            #pragma omp section // Assigned to a separate thread [cite: 126]
            {
                int s = 0;
                for(int i=0; i<5; i++) s += A[i];
                printf("Thread %d computed Sum: %d\n", omp_get_thread_num(), s);
            }
            #pragma omp section // Assigned to a separate thread [cite: 126]
            {
                int p = 1;
                for(int i=0; i<5; i++) p *= B[i];
                printf("Thread %d computed Prod: %d\n", omp_get_thread_num(), p);
            }
            #pragma omp section // Assigned to a separate thread [cite: 126]
            {
                int m = C[0];
                for(int i=1; i<5; i++) if(C[i] > m) m = C[i];
                printf("Thread %d computed Max: %d\n", omp_get_thread_num(), m);
            }
        }
    }
    end = omp_get_wtime();
    printf("Parallel Time: %f\n", end - start);

    return 0;
}






//vector/array sum with reduction
#include <stdio.h>
#include <omp.h>

int main() {
    int n = 100;
    int A[100];
    int sum_seq = 0, sum_par = 0;

    // Initialize array [cite: 250]
    for(int i = 0; i < n; i++) A[i] = 1;

    // Sequential Version [cite: 251]
    for(int i = 0; i < n; i++) sum_seq += A[i];

    // Parallel Version with Reduction [cite: 253]
    #pragma omp parallel for reduction(+:sum_par)
    for(int i = 0; i < n; i++) sum_par += A[i];

    printf("Sequential Sum: %d\n", sum_seq);
    printf("Parallel Sum:   %d\n", sum_par);
    return 0;
}











//max min finding in an array
#include <stdio.h>
#include <omp.h>
#include <limits.h>

int main() {
    int arr[20] = {15, 2, 8, 45, 1, 99, 23, 54, 12, 6, 77, 34, 11, 5, 9, 21, 18, 40, 3, 66};
    int minVal = INT_MAX, maxVal = INT_MIN;

    // Version A: Reduction [cite: 267]
    #pragma omp parallel for reduction(min:minVal) reduction(max:maxVal)
    for(int i = 0; i < 20; i++) {
        if(arr[i] < minVal) minVal = arr[i];
        if(arr[i] > maxVal) maxVal = arr[i];
    }
    printf("Reduction - Min: %d, Max: %d\n", minVal, maxVal);

    // Resetting values for Version B
    minVal = INT_MAX; maxVal = INT_MIN;

    // Version B: Critical [cite: 270]
    #pragma omp parallel for
    for(int i = 0; i < 20; i++) {
        #pragma omp critical
        {
            if(arr[i] < minVal) minVal = arr[i];
            if(arr[i] > maxVal) maxVal = arr[i];
        }
    }
    printf("Critical  - Min: %d, Max: %d\n", minVal, maxVal);

    return 0;
}







//Matrix Multiplication with Nested Parallelism
#include <stdio.h>
#include <omp.h>

#define N 200

int main() {
    int A[N][N], B[N][N], C[N][N];
    double start, end;

    // Initialize matrices
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            A[i][j] = 1; B[i][j] = 1;
        }
    }

    start = omp_get_wtime();
    // Parallelize the outer loop [cite: 304]
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            // Inner loop accumulation using reduction [cite: 305]
            #pragma omp parallel for reduction(+:sum)
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
    end = omp_get_wtime();

    printf("Matrix Multiplication Completed in %f seconds\n", end - start);
    return 0;
}