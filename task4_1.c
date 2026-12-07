#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    pid_t pid = getpid();
    pid_t ppid = getppid();

    printf("Мой PID:  %d\n", (int)pid);
    printf("Мой PPID: %d\n", (int)ppid);

    return 0;
}