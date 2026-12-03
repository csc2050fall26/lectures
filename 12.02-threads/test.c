#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

#define SIZE 16

/* NOTE: Since "pthread_create" has to work with any function, the function it
 *       is given must take a single void pointer. If we need multiple args, we
 *       can encapsulate them in a single structure. */
typedef struct Arg {
    int *arr;
    int n;
} Arg;

/* intcmp: Compares two integers. */
int intcmp(const void *a, const void *b) {
    return *((int *)a) - *((int *)b);
}

/* NOTE: We the programmers then know that the pointer passed here is actually
 *       a pointer to an Arg structure; we can cast that pointer and extract
 *       the encapsulated information accordingly. */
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

    /* NOTE: Just as "fork" does not wait for a child process to terminate,
     *       "pthread_create" does not wait for a new thread to terminate;
     *       we must call "pthread_join" if we have nothing else to do. */

    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);

    for (i = 0; i < SIZE - 1; i++) {
        printf("%d, ", arr[i]);
    }

    printf("%d\n", arr[i]);
    return 0;
}
