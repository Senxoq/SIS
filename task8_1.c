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

int main(void) {
    int msqid;
    struct msgbuf msg;

    msqid = msgget(KEY, IPC_CREAT | 0666);
    if (msqid == -1) {
        fprintf(stderr, "msgget failed: %s\n", strerror(errno));
        return 1;
    }

    char input[64];
    printf("Введите целое число: ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Ошибка чтения ввода\n");
        return 1;
    }
    input[strcspn(input, "\n")] = '\0';

    msg.mtype = MSG_REQUEST;
    snprintf(msg.mtext, MAX_TEXT, "%s", input);
    if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
        fprintf(stderr, "msgsnd failed: %s\n", strerror(errno));
        return 1;
    }

    if (msgrcv(msqid, &msg, MAX_TEXT, MSG_RESPONSE, 0) == -1) {
        fprintf(stderr, "msgrcv failed: %s\n", strerror(errno));
        return 1;
    }

    printf("Число %s простое? %s\n", input, msg.mtext);

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        fprintf(stderr, "msgctl(IPC_RMID) failed: %s\n", strerror(errno));
        return 1;
    }

    return 0;
}