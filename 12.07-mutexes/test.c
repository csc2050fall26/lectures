#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

#define SIZE 16384

typedef struct Arg {
    int x;
    int *arr;
    int n;
} Arg;

/* NOTE: Since threads share a memory segment, they all have access to the same
 *       data segment; rather than piping results back to the main thread, we
 *       can simply increment the same global counter... */
static int count = 0;

/* NOTE: ...this creates a "race condition": two threads are "racing" to access
 *       the same global. Depending on who wins the race, that global counter
 *       may only appear to be incremented once. */
static pthread_mutex_t lock;

void *search(void *ptr) {
    Arg *arg = (Arg *)ptr;
    int i;

    for (i = 0; i < arg->n; i++) {
        if (arg->arr[i] == arg->x) {

            /* NOTE: The body of this "if" statement is the "critical section":
             *       the fragment of code that only one thread can be allowed
             *       to execute at any given point in time. */

            pthread_mutex_lock(&lock);

            /* NOTE: By definition, only one thread may possess "lock" at a
             *       time, thus, only one may return from "pthread_mutex_lock"
             *       and execute the code below at a time. */

            count++;

            /* NOTE: Only "lock" itself is mutually exclusive; threads must
             *       cooperatively agree to acquire "lock" before incrementing
             *       "count", which is just an ordinary integer. */

            pthread_mutex_unlock(&lock);
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int arr[SIZE], i;
    pthread_t tids[2];
    Arg args[2];

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 10;
    }

    args[0].x = strtol(argv[1], NULL, 10);
    args[0].arr = arr;
    args[0].n = SIZE / 2;
    args[1].x = strtol(argv[1], NULL, 10);
    args[1].arr = arr + SIZE / 2;
    args[1].n = SIZE - SIZE / 2;

    pthread_mutex_init(&lock, NULL);
    pthread_create(&tids[0], NULL, search, &args[0]);
    pthread_create(&tids[1], NULL, search, &args[1]);
    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);
    pthread_mutex_destroy(&lock);

    /*
    for (i = 0; i < SIZE - 1; i++) {
        printf("%d, ", arr[i]);
    }

    printf("%d\n", arr[i]);
    */

    printf("%d\n", count);
    return 0;
}
