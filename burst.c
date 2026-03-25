/* burst.c
   Random-burst pattern: choose a random base index, then read a contiguous block (burst).
   Compile: gcc -O0 -static -o burst burst.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#ifndef ARRAY_BYTES
#define ARRAY_BYTES (16 * 1024 * 1024)   /* 16 MB working set */
#endif

#ifndef BURST_LEN
#define BURST_LEN (1024)                 /* burst length in ints (1024 * 4B = 4KB) */
#endif

#ifndef BURST_COUNT
#define BURST_COUNT (20000)              /* number of bursts */
#endif

int main(int argc, char **argv) {
    size_t elems = ARRAY_BYTES / sizeof(int);
    int *arr = (int*) malloc(sizeof(int) * elems);
    if (!arr) { perror("malloc"); return 1; }

    /* initialize */
    for (size_t i = 0; i < elems; ++i) arr[i] = (int)i;

    srand(42); /* reproducible */

    long long sum = 0;
    for (int b = 0; b < BURST_COUNT; ++b) {
        size_t base = rand() % (elems > BURST_LEN ? elems - BURST_LEN : 1);
        for (size_t i = 0; i < BURST_LEN; ++i) {
            sum += arr[base + i];
        }
    }

    printf("burst done, sum=%lld\n", sum);
    return 0;
}

