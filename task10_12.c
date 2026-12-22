#define _POSIX_C_SOURCE 200809L

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  cond = PTHREAD_COND_INITIALIZER;

static int N;
static int bear_section;
static int bear_found = 0;
static int returned = 0;
static int stop = 0;

static void *bear_thread(void *arg)
{
    (void)arg;
    while (1) {
        pthread_mutex_lock(&mtx);
        if (stop) {
            pthread_mutex_unlock(&mtx);
            break;
        }
        bear_section = rand() % N;
        pthread_mutex_unlock(&mtx);
        usleep((useconds_t)(200000 + rand() % 800000));
    }
    return NULL;
}

static void *swarm_thread(void *arg)
{
    int id = *(int *)arg;

    while (1) {
        pthread_mutex_lock(&mtx);
        if (stop) {
            pthread_mutex_unlock(&mtx);
            break;
        }
        pthread_mutex_unlock(&mtx);

        usleep((useconds_t)(300000 + rand() % 700000));

        pthread_mutex_lock(&mtx);
        if (stop) {
            pthread_mutex_unlock(&mtx);
            break;
        }

        if (bear_section == id && !bear_found) {
            bear_found = 1;
            printf("[Swarm %d] Found Winnie-the-Pooh at section %d! "
                   "Punishing...\n", id, id);
            pthread_mutex_unlock(&mtx);

            usleep(1500000);

            pthread_mutex_lock(&mtx);
            printf("[Swarm %d] Punishment done, returning to hive.\n", id);
            stop = 1;
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mtx);
            break;
        } else {
            returned++;
            printf("[Swarm %d] Section %d searched, bear not found. "
                   "Returning to hive (%d/%d).\n", id, id, returned, N);

            if (returned == N) {
                stop = 1;
                pthread_cond_broadcast(&cond);
            }
            pthread_mutex_unlock(&mtx);
            break;
        }
    }
    return NULL;
}

static void on_sigint(int sig)
{
    (void)sig;
    pthread_mutex_lock(&mtx);
    stop = 1;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mtx);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <N>\n", argv[0]);
        return 1;
    }
    N = atoi(argv[1]);
    if (N <= 0) {
        fprintf(stderr, "N must be > 0\n");
        return 1;
    }

    srand((unsigned)time(NULL));

    struct sigaction sa;
    sa.sa_handler = on_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    pthread_t bear;
    pthread_t *swarms = malloc(sizeof(pthread_t) * (size_t)N);
    int *ids = malloc(sizeof(int) * (size_t)N);
    if (!swarms || !ids) {
        perror("malloc");
        return 1;
    }

    if (pthread_create(&bear, NULL, bear_thread, NULL) != 0) {
        perror("pthread_create bear");
        return 1;
    }
    for (int i = 0; i < N; i++) {
        ids[i] = i;
        if (pthread_create(&swarms[i], NULL, swarm_thread, &ids[i]) != 0) {
            perror("pthread_create swarm");
            return 1;
        }
    }

    pthread_join(bear, NULL);
    for (int i = 0; i < N; i++) {
        pthread_join(swarms[i], NULL);
    }

    if (bear_found) {
        printf("\nResult: Winnie-the-Pooh found and punished.\n");
    } else {
        printf("\nResult: Winnie-the-Pooh not found, all swarms returned.\n");
    }

    free(swarms);
    free(ids);
    return 0;
}
