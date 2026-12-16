#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define NUM_THREADS 4
#define WORK_ITERATIONS 20

static volatile sig_atomic_t stop_flag = 0;

static void handle_sigint(int sig) {
    (void)sig;
    stop_flag = 1;
}

static void* worker(void* arg) {
    int id = *(int*)arg;
    printf("[Поток %d] стартовал, tid=%lu\n", id, (unsigned long)pthread_self());
    fflush(stdout);

    for (int i = 0; i < WORK_ITERATIONS && !stop_flag; i++) {
        sleep(1);
        printf("[Поток %d] итерация %d\n", id, i + 1);
        fflush(stdout);
    }

    printf("[Поток %d] завершается\n", id);
    fflush(stdout);
    return NULL;
}

int main(void) {
    pthread_t tids[NUM_THREADS];
    int ids[NUM_THREADS];
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_sigint;
    sigaction(SIGINT, &sa, NULL);

    printf("PID=%d, запускаю %d потоков. Нажмите Ctrl+C для остановки.\n",
        getpid(), NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        int rc = pthread_create(&tids[i], NULL, worker, &ids[i]);
        if (rc != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(rc));
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_join(tids[i], NULL);
        if (rc != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(rc));
            return 1;
        }
    }

    printf("Все потоки завершены.\n");
    return 0;
}