#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        fprintf(stderr, "pipe: %s\n", strerror(errno));
        return 1;
    }

    pid_t pid_w = fork();
    if (pid_w == -1) {
        fprintf(stderr, "fork (w): %s\n", strerror(errno));
        return 1;
    }
    if (pid_w == 0) {
 
        close(fd[0]);
        if (dup2(fd[1], STDOUT_FILENO) == -1) {
            fprintf(stderr, "dup2 (w): %s\n", strerror(errno));
            _exit(1);
        }
        close(fd[1]);
        execlp("w", "w", (char*)NULL);
        fprintf(stderr, "execlp w: %s\n", strerror(errno));
        _exit(127);
    }

    pid_t pid_wc = fork();
    if (pid_wc == -1) {
        fprintf(stderr, "fork (wc): %s\n", strerror(errno));
        return 1;
    }
    if (pid_wc == 0) {
        close(fd[1]);
        if (dup2(fd[0], STDIN_FILENO) == -1) {
            fprintf(stderr, "dup2 (wc): %s\n", strerror(errno));
            _exit(1);
        }
        close(fd[0]);
        execlp("wc", "wc", "-l", (char*)NULL);
        fprintf(stderr, "execlp wc: %s\n", strerror(errno));
        _exit(127);
    }

    close(fd[0]);
    close(fd[1]);

    int status;
    waitpid(pid_w, &status, 0);
    waitpid(pid_wc, &status, 0);

    return 0;
}