#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(void) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
       
        printf("Потомок (PID=%d) запускает mc...\n", (int)getpid());

        execl("/usr/bin/mc", "mc", (char*)NULL);

    
        fprintf(stderr, "execl failed: %s\n", strerror(errno));
        _exit(EXIT_FAILURE);  
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    if (WIFEXITED(status)) {
        printf("Потомок завершился с кодом %d\n", WEXITSTATUS(status));
    }

    return EXIT_SUCCESS;
}