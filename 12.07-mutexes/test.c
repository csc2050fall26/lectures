#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

#define SIZE 16384

typedef struct Arg {
    int x;
    int *arr;
    int n;
} Arg;

/* NOTE: Since threads share resources such as a data segment, in order to
 *       communicate our results back to "main", we can simply leave them in a
 *       global that all threads can access... */
int count = 0;

/* NOTE: ...this creates a "race condition", where two threads are "racing" to
 *       increment the same global. Depending on the order, it may only be
 *       incremented once; the count must be protected by a mutex lock. */
pthread_mutex_t lock;

void *search(void *ptr) {
    Arg *arg = (Arg *)ptr;
    int i;

    for (i = 0; i < arg->n; i++) {
        if (arg->arr[i] == arg->x) {

            /* NOTE: The body of this "if" statement is the "critical"
             *       section: the fragment of code that only one thread can
             *       be allowed to execute at a time. */

            pthread_mutex_lock(&lock);

            /* NOTE: By definition, only one thread may possess the lock at a
             *       time, thus, only one may return from "pthread_mutex_lock"
             *       and execute the code below at a time. */

            count++;

            /* NOTE: Note that only "lock" is mutually exclusive; threads must
             *       cooperatively agree to acquire "lock" before mutating
             *       "count" (which is just an ordinary integer). */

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
