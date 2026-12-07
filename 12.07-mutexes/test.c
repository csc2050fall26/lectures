#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

#define SIZE 16

typedef struct Argument {
    int x;
    int *arr;
    int n;
} Argument;

void *search(void *ptr) {
    return NULL;
}

int main(int argc, char *argv[]) {
    int arr[SIZE], i, count = 0;
    pthread_t tids[2];
    Argument args[2];

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 10;
    }

    args[0].x = strtol(argv[1], NULL, 10);
    args[0].arr = arr;
    args[0].n = SIZE / 2;
    args[1].x = strtol(argv[1], NULL, 10);
    args[1].arr = arr + SIZE / 2;
    args[1].n = SIZE - SIZE / 2;

    pthread_create(&tids[0], NULL, search, &args[0]);
    pthread_create(&tids[1], NULL, search, &args[1]);

    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);

    printf("%d\n", count);
    return 0;
}
