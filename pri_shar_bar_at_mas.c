 
// Demonstration of OpenMP private and shared variables in C
 #include <stdio.h>
#include <omp.h>

int main() {
    int x = 10;

    // Part 1: Private Demonstration
    #pragma omp parallel private(x) num_threads(4)
    {
        x = omp_get_thread_num(); 
        printf("Thread %d (private): x = %d\n", omp_get_thread_num(), x);
    }
    printf("After private block: x = %d\n\n", x); // x remains 10

    // Part 2: Shared Demonstration
    #pragma omp parallel shared(x) num_threads(4)
    {
        #pragma omp atomic // Added atomic to ensure correct increment for demo
        x += 1; 
    }
    printf("After shared block (incremented by 4 threads): x = %d\n", x); 

    return 0;
}





// Demonstration of OpenMP atomic operations in C, counter 1000
#include <stdio.h>
#include <omp.h>

int main() {
    int counter = 0;

    // (a) Without Atomic
    #pragma omp parallel num_threads(16)
    {
        for(int i = 0; i < 100; i++) {
            counter++; // Race condition likely
        }
    }
    printf("Counter without atomic: %d (Expected: 1600)\n", counter);

    // (b) With Atomic
    counter = 0;
    #pragma omp parallel num_threads(16)
    {
        for(int i = 0; i < 100; i++) {
            #pragma omp atomic // Safe update
            counter++;
        }
    }
    printf("Counter with atomic: %d (Expected: 1600)\n", counter);

    return 0;
}









// Demonstration of OpenMP master thread
#include <stdio.h>
#include <omp.h>

int main() {
    #pragma omp parallel num_threads(8)
    {
        #pragma omp master // Only thread 0 executes
        {
            printf("LOG: Parallel region starting...\n");
        }

        printf("Thread %d is performing work.\n", omp_get_thread_num());

        #pragma omp barrier // Ensure work is done before final log

        #pragma omp master // Only thread 0 executes
        {
            printf("LOG: All work done.\n");
        }
    }
    return 0;
}










//combines shared, private, and atomic concepts to sum an array in two different ways
#include <stdio.h>
#include <omp.h>

int main() {
    int arr[100];
    for(int i = 0; i < 100; i++) arr[i] = i + 1; // Values 1-100
    int total_sum = 0;

    // Method A: Shared variable with Atomic
    #pragma omp parallel for shared(total_sum)
    for(int i = 0; i < 100; i++) {
        #pragma omp atomic
        total_sum += arr[i];
    }
    printf("Method A (Atomic) Total Sum: %d\n\n", total_sum);

    // Method B: Private partial sums
    total_sum = 0; 
    #pragma omp parallel
    {
        int partial_sum = 0; // Private by default as declared inside
        
        #pragma omp for
        for(int i = 0; i < 100; i++) {
            partial_sum += arr[i];
        }
        
        printf("Thread %d partial sum: %d\n", omp_get_thread_num(), partial_sum);
        
        #pragma omp atomic
        total_sum += partial_sum;
    }
    printf("Method B (Partial Sums) Total Sum: %d\n", total_sum);

    return 0;
}