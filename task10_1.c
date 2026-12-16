#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

static int M;
static int N;
static int bear_section;
static int next_section = 0;
static int found = 0;
static int found_by = -1;
static int found_section = -1;

static pthread_mutex_t pool_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t found_mutex = PTHREAD_MUTEX_INITIALIZER;

struct thread_arg {
    int id;
};

static void random_sleep(int max_us) {
    if (max_us <= 0) return;
    int us = rand() % max_us;
    usleep(us);
}

static void* bee_thread(void* arg) {
    struct thread_arg* ta = (struct thread_arg*)arg;
    int my_id = ta->id;

    for (;;) {
        int section;

        pthread_mutex_lock(&pool_mutex);
        if (found || next_section >= M) {
            pthread_mutex_unlock(&pool_mutex);
            break;
        }
        section = next_section++;
        pthread_mutex_unlock(&pool_mutex);

        printf("Стая %d прочёсывает участок %d...\n", my_id, section);
        fflush(stdout);
        random_sleep(300000);

        if (section == bear_section) {
            pthread_mutex_lock(&found_mutex);
            if (!found) {
                found = 1;
                found_by = my_id;
                found_section = section;
                printf("Стая %d НАШЛА медведя на участке %d! Начинаем наказание...\n",
                    my_id, section);
                fflush(stdout);
                usleep(200000);
                printf("Стая %d закончила наказание и возвращается в улей.\n", my_id);
                fflush(stdout);
            }
            pthread_mutex_unlock(&found_mutex);
            break;
        }
        else {
            printf("Стая %d: на участке %d медведя нет, возвращается в улей.\n",
                my_id, section);
            fflush(stdout);
        }
    }

    return NULL;
}

int main(void) {
    srand((unsigned)time(NULL));

    printf("Введите число участков леса M: ");
    if (scanf("%d", &M) != 1 || M <= 0) {
        fprintf(stderr, "Некорректное M\n");
        return 1;
    }
    printf("Введите число стай пчёл N: ");
    if (scanf("%d", &N) != 1 || N <= 0) {
        fprintf(stderr, "Некорректное N\n");
        return 1;
    }

    bear_section = rand() % M;
    printf("Медведь сидит на участке %d (это секрет, пчёлы не знают)\n\n", bear_section);

    pthread_t* threads = calloc(N, sizeof(pthread_t));
    struct thread_arg* args = calloc(N, sizeof(struct thread_arg));
    if (!threads || !args) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        free(threads); free(args);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        args[i].id = i;
        int rc = pthread_create(&threads[i], NULL, bee_thread, &args[i]);
        if (rc != 0) {
            fprintf(stderr, "pthread_create failed for thread %d: %s\n", i, strerror(rc));
            for (int j = 0; j < i; j++) pthread_join(threads[j], NULL);
            free(threads); free(args);
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc != 0) {
            fprintf(stderr, "pthread_join failed for thread %d: %s\n", i, strerror(rc));
        }
    }

    printf("\n=== ИТОГ ===\n");
    if (found) {
        printf("Медведь найден стаей %d на участке %d и наказан.\n",
            found_by, found_section);
    }
    else {
        printf("Медведь не найден.\n");
    }
    printf("Всего участков: %d, прочесано: %d, стай: %d\n", M, next_section, N);

    free(threads);
    free(args);
    return 0;
}