#include <stdlib.h>
#include <stdio.h>

#define SIZE 16

/* intcmp: Compares two integers. */
int intcmp(const void *a, const void *b) {
    return *((int *)a) - *((int *)b);
}

int main(void) {
    int arr[SIZE], i;

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 10;
    }

    qsort(arr, SIZE, sizeof(int), intcmp);

    for (i = 0; i < SIZE - 1; i++) {
        printf("%d, ", arr[i]);
    }

    printf("%d\n", arr[i]);
    return 0;
}
