#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid;

    printf("До fork: PID=%d, PPID=%d\n", (int)getpid(), (int)getppid());

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        printf("Потомок:   PID=%d, PPID=%d (родитель был %d)\n",
            (int)getpid(), (int)getppid(), (int)pid);
    }
    else {
        printf("Родитель:  PID=%d, PPID=%d (создан потомок %d)\n",
            (int)getpid(), (int)getppid(), (int)pid);
        wait(NULL);
    }

    return 0;
}