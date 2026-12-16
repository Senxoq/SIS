#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

typedef struct {
    const long* arr;
    size_t start;
    size_t end;
    long local_sum;
} ThreadArg;

static void* sum_positive(void* arg) {
    ThreadArg* a = (ThreadArg*)arg;
    long s = 0;
    for (size_t i = a->start; i < a->end; i++) {
        if (a->arr[i] > 0) s += a->arr[i];
    }
    a->local_sum = s;
    return NULL;
}

int main(void) {
    size_t K, N;
    printf("Введите K (размер массива) и N (число потоков, N<=K): ");
    if (scanf("%zu %zu", &K, &N) != 2 || K == 0 || N == 0 || N > K) {
        fprintf(stderr, "Некорректные параметры\n");
        return 1;
    }

    long* arr = malloc(K * sizeof(long));
    if (!arr) {
        fprintf(stderr, "malloc: %s\n", strerror(errno));
        return 1;
    }

    printf("Введите %zu элементов массива:\n", K);
    for (size_t i = 0; i < K; i++) {
        if (scanf("%ld", &arr[i]) != 1) {
            fprintf(stderr, "Ошибка ввода элемента %zu\n", i);
            free(arr);
            return 1;
        }
    }

    pthread_t* tids = malloc(N * sizeof(pthread_t));
    ThreadArg* args = malloc(N * sizeof(ThreadArg));
    if (!tids || !args) {
        fprintf(stderr, "malloc: %s\n", strerror(errno));
        free(arr); free(tids); free(args);
        return 1;
    }

    size_t base = K / N;
    size_t rem = K % N;
    size_t pos = 0;
    for (size_t i = 0; i < N; i++) {
        size_t len = base + (i < rem ? 1 : 0);
        args[i].arr = arr;
        args[i].start = pos;
        args[i].end = pos + len;
        args[i].local_sum = 0;
        pos += len;

        int rc = pthread_create(&tids[i], NULL, sum_positive, &args[i]);
        if (rc != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(rc));
            for (size_t j = 0; j < i; j++) pthread_join(tids[j], NULL);
            free(arr); free(tids); free(args);
            return 1;
        }
    }

    for (size_t i = 0; i < N; i++) {
        int rc = pthread_join(tids[i], NULL);
        if (rc != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(rc));
        }
    }

    long total = 0;
    for (size_t i = 0; i < N; i++) total += args[i].local_sum;

    printf("Сумма положительных элементов: %ld\n", total);

    free(arr); free(tids); free(args);
    return 0;
}