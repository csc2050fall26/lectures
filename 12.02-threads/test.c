#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

#define SIZE 16

/* NOTE: Since "pthread_create" has to work with any function, all of those
 *       functions must have the same type signature: they must take a void
 *       pointer, which could point to a structure of multiple arguments. */
typedef struct Arg {
    int *arr;
    int n;
} Arg;

/* intcmp: Compares two integers. */
int intcmp(const void *a, const void *b) {
    return *((int *)a) - *((int *)b);
}

/* NOTE: Inside of this function, we know that the argument we passed will
 *       actually be a pointer to an Arg structure, so we can cast that pointer
 *       appropriately and extract its members. */
void *sort(void *ptr) {
    Arg *arg = (Arg *)ptr;

    qsort(arg->arr, arg->n, sizeof(int), intcmp);
    return NULL;
}

int main(void) {
    int arr[SIZE], i;
    pthread_t tids[2];
    Arg args[2];

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 10;
    }

    args[0].arr = arr;
    args[0].n = SIZE / 2;
    args[1].arr = arr + SIZE / 2;
    args[1].n = SIZE - SIZE / 2;

    pthread_create(&tids[0], NULL, sort, &args[0]);
    pthread_create(&tids[1], NULL, sort, &args[1]);

    /* NOTE: When a thread is created, the function it is passed acts as its
     *       "main": once the function returns, the thread terminates; joining
     *       waits for a thread to terminate. */

    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);

    for (i = 0; i < SIZE - 1; i++) {
        printf("%d, ", arr[i]);
    }

    printf("%d\n", arr[i]);
    return 0;
}
