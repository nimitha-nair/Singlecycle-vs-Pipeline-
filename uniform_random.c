#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N (16 * 1024 * 1024)   // number of elements (16M ints = 64MB array)
#define ITERS 2000000          // number of random memory accesses

int main() {
    int *a = malloc(sizeof(int) * N);
    if (!a) {
        printf("Allocation failed!\n");
        return 1;
    }

    // Initialize array to avoid reading uninitialized memory
    for (int i = 0; i < N; i++) {
        a[i] = i;
    }

    // Fixed seed for reproducible experiment
    srand(42);

    long long sum = 0;

    for (int i = 0; i < ITERS; i++) {
        int idx = rand() % N;
        sum += a[idx];
    }

    printf("Done %lld\n", sum);

    free(a);
    return 0;
}

