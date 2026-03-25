/* stride.c
   Stride access pattern: walks an array with a fixed stride (in bytes).
   Compile: gcc -O0 -static -o stride stride.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef ARRAY_BYTES
#define ARRAY_BYTES (16 * 1024 * 1024)   /* working set: 16 MB */
#endif

#ifndef STRIDE_BYTES
#define STRIDE_BYTES 64                  /* stride in bytes (64 = one cache line) */
#endif

#ifndef ITERS
#define ITERS 2000000
#endif

int main(int argc, char **argv) {
    size_t elems = ARRAY_BYTES / sizeof(int);
    int *arr = (int*) malloc(sizeof(int) * elems);
    if (!arr) { perror("malloc"); return 1; }

    /* initialize so reads are defined */
    for (size_t i = 0; i < elems; ++i) arr[i] = (int)i;

    size_t stride_elems = STRIDE_BYTES / sizeof(int);
    if (stride_elems == 0) stride_elems = 1;

    long long sum = 0;
    size_t index = 0;

    for (size_t it = 0; it < ITERS; ++it) {
        sum += arr[index];
        index += stride_elems;
        if (index >= elems) index = index % stride_elems; /* wrap preserving stride */
    }

    printf("stride done, sum=%lld\n", sum);
    return 0;
}

