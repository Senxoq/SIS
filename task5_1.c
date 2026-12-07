#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Использование: %s [-SIGNAL] PID\n", argv[0]);
        fprintf(stderr, "Пример: %s -9 1234\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sig = SIGTERM; 
    pid_t pid;

    if (argc == 3) {
       
        const char* sigarg = argv[1];
        if (sigarg[0] != '-') {
            fprintf(stderr, "Ошибка: сигнал должен начинаться с '-'\n");
            return EXIT_FAILURE;
        }
        sigarg++;  

        if (sigarg[0] >= '0' && sigarg[0] <= '9') {
            sig = atoi(sigarg);
        }
        else {
           
            if (strncasecmp(sigarg, "SIG", 3) == 0) sigarg += 3;
            if (strcasecmp(sigarg, "KILL") == 0) sig = SIGKILL;
            else if (strcasecmp(sigarg, "TERM") == 0) sig = SIGTERM;
            else if (strcasecmp(sigarg, "INT") == 0) sig = SIGINT;
            else if (strcasecmp(sigarg, "HUP") == 0) sig = SIGHUP;
            else if (strcasecmp(sigarg, "STOP") == 0) sig = SIGSTOP;
            else {
                fprintf(stderr, "Неизвестный сигнал: %s\n", sigarg);
                return EXIT_FAILURE;
            }
        }
        pid = (pid_t)atoi(argv[2]);
    }
    else {
        pid = (pid_t)atoi(argv[1]);
    }

    if (pid <= 0) {
        fprintf(stderr, "Некорректный PID: %s\n", argv[argc - 1]);
        return EXIT_FAILURE;
    }

    if (kill(pid, sig) == -1) {
        fprintf(stderr, "kill(%d, %d) failed: %s\n", pid, sig, strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Сигнал %d отправлен процессу %d\n", sig, pid);
    return EXIT_SUCCESS;
}