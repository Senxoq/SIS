#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define KEY 0x1234
#define MSG_REQUEST  1
#define MSG_RESPONSE 2
#define MAX_TEXT 256

struct msgbuf {
    long mtype;
    char mtext[MAX_TEXT];
};

static int is_prime(long n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int main(void) {
    int msqid;
    struct msgbuf msg;

    msqid = msgget(KEY, 0666);
    if (msqid == -1) {
        fprintf(stderr, "msgget failed (очередь не создана?): %s\n", strerror(errno));
        return 1;
    }

    printf("Сервер запущен, ожидаю сообщения...\n");
    fflush(stdout);

    for (;;) {
        if (msgrcv(msqid, &msg, MAX_TEXT, MSG_REQUEST, 0) == -1) {
            fprintf(stderr, "msgrcv failed: %s\n", strerror(errno));
            return 1;
        }

        long num = atol(msg.mtext);
        printf("Получено число: %ld\n", num);
        fflush(stdout);

        msg.mtype = MSG_RESPONSE;
        snprintf(msg.mtext, MAX_TEXT, "%s", is_prime(num) ? "да" : "нет");

        if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
            fprintf(stderr, "msgsnd failed: %s\n", strerror(errno));
            return 1;
        }

        if (num == 0) {
            printf("Получен 0, сервер завершает работу.\n");
            break;
        }
    }

    return 0;
}