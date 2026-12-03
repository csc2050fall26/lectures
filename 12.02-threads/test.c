#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

#define SIZE 16

/* NOTE: Since "pthread_create" has to work with any function, the functions it
 *       is given can only take a void pointer. If we need more arguments, they
 *       could be encapsulated in a structure... */
typedef struct Arg {
    int *arr;
    int n;
} Arg;

/* intcmp: Compares two integers. */
int intcmp(const void *a, const void *b) {
    return *((int *)a) - *((int *)b);
}

/* NOTE: ...once the function is called, we know the argument will actually be
 *       a pointer to an "Arg" structure, so we can cast the pointer and access
 *       the encapsulated members appropriately. */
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

    /* NOTE: This is data parallelism: we are splitting the overall dataset in
     *       half and operating on each half in parallel. */

    args[0].arr = arr;
    args[0].n = SIZE / 2;
    args[1].arr = arr + SIZE / 2;
    args[1].n = SIZE - SIZE / 2;

    /* NOTE: Since we are parallelizing two subproblems of the same overall
     *       problem, it makes more sense to use threads than processes. */

    pthread_create(&tids[0], NULL, sort, &args[0]);
    pthread_create(&tids[1], NULL, sort, &args[1]);

    /* NOTE: Just as "fork" does not wait for a child process to terminate,
     *       "pthread_create" does not wait for a new thread to terminate. */

    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);

    for (i = 0; i < SIZE - 1; i++) {
        printf("%d, ", arr[i]);
    }

    printf("%d\n", arr[i]);
    return 0;
}
