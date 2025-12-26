#include <stdio.h>
#include <omp.h>

int main() {
    // 1. Setup: Fix the number of threads to 4 for clear observation
    omp_set_num_threads(4); 

    // --- PART A: WITHOUT ORDERED ---
    // The output here will be random/nondeterministic
    printf("Without ordered:\n");
    #pragma omp parallel for
    for (int i = 0; i < 10; i++) {
        printf("Iteration %d executed by thread %d\n", i, omp_get_thread_num());
    }

    // --- PART B: WITH ORDERED ---
    // This forces sequential output (0, 1, 2...) even though work is parallel
    printf("\nWith ordered:\n");
    
    // Note: The 'ordered' clause must be in the parallel for header
    #pragma omp parallel for ordered num_threads(4)
    for (int i = 0; i < 10; i++) {
        
        // Imagine complex parallel computation happens here...

        // The specific block that must be sequential
        #pragma omp ordered
        {
            printf("Iteration %d executed by thread %d\n", i, omp_get_thread_num());
        }
    }

    return 0;
}





//compute square of numbers from 1 to 20 in parallel ordered and unordered
#include <stdio.h>
#include <omp.h>

int main() {
    int n = 20;
    double start, end;

    // --- Part 1: Without Ordered ---
    printf("Execution WITHOUT Ordered (Random Order):\n");
    start = omp_get_wtime();
    #pragma omp parallel for num_threads(4)
    for (int i = 1; i <= n; i++) {
        int square = i * i;
        printf("Thread %d computed square of %d = %d\n", omp_get_thread_num(), i, square);
    }
    end = omp_get_wtime();
    double time_unordered = end - start;

    // --- Part 2: With Ordered ---
    printf("\nExecution WITH Ordered (Sequential Order):\n");
    start = omp_get_wtime();
    #pragma omp parallel for ordered num_threads(4)
    for (int i = 1; i <= n; i++) {
        int square = i * i;
        
        // This forces the printing to wait for the correct iteration index
        #pragma omp ordered
        {
            printf("Thread %d computed square of %d = %d\n", omp_get_thread_num(), i, square);
        }
    }
    end = omp_get_wtime();
    double time_ordered = end - start;

    // --- Results Comparison ---
    printf("\nTime without ordered: %f seconds\n", time_unordered);
    printf("Time with ordered:    %f seconds\n", time_ordered);
    printf("Difference:           %f seconds\n", time_ordered - time_unordered);

    return 0;
}










//Parallel MergeSort with Ordered Output
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// Standard Merge Function
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

// Sequential MergeSort for the individual segments
void mergesort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergesort(arr, left, mid);
        mergesort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int main() {
    int n = 16;
    int arr[16];
    double start, end;

    // 1. Generate 16 random integers
    for (int i = 0; i < n; i++) arr[i] = rand() % 100;

    printf("Original Array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    start = omp_get_wtime(); //

    // 2. Split into 4 parts and sort in parallel
    // Each thread handles one segment (0-3, 4-7, 8-11, 12-15)
    #pragma omp parallel for ordered num_threads(4)
    for (int s = 0; s < 4; s++) {
        int left = s * 4;
        int right = left + 3;

        // Sort each part
        mergesort(arr, left, right);

        // 4. Use ordered to print segments in sequence (1 -> 4)
        #pragma omp ordered
        {
            printf("Segment %d (Thread %d): ", s + 1, omp_get_thread_num());
            for (int i = left; i <= right; i++) {
                printf("%d ", arr[i]);
            }
            printf("\n");
        }
    }

    end = omp_get_wtime();
    printf("\nExecution Time: %f seconds\n", end - start); //

    return 0;
}









//Matrix Multiplication with Ordered and Unordered Output
#include <stdio.h>
#include <omp.h>

#define N 4

int main() {
    int A[N][N], B[N][N], C[N][N];
    double start, end;

    // Initialize matrices with simple values
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i * j;
            C[i][j] = 0;
        }
    }

    // --- VERSION 1: WITHOUT ORDERED ---
    printf("--- Version 1: Without Ordered (Random Output Order) ---\n");
    start = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;

            // Output can be scrambled due to parallel execution
            printf("C[%d][%d] = %d (Thread %d)\n", i, j, C[i][j], omp_get_thread_num());
        }
    }

    end = omp_get_wtime();
    double time_unordered = end - start;

    // --- VERSION 2: WITH ORDERED ---
    printf("\n--- Version 2: With Ordered (Sequential Row-Column Order) ---\n");
    start = omp_get_wtime();

    // 'ordered' must be on the loop directive if you use '#pragma omp ordered' inside
    #pragma omp parallel for collapse(2) ordered
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;

            // Only this printing is forced to be in loop-iteration order
            #pragma omp ordered
            {
                printf("C[%d][%d] = %d (Thread %d)\n", i, j, C[i][j], omp_get_thread_num());
            }
        }
    }

    end = omp_get_wtime();
    double time_ordered = end - start;

    printf("\nTime without ordered: %f seconds\n", time_unordered);
    printf("Time with ordered:    %f seconds\n", time_ordered);

    return 0;
}

