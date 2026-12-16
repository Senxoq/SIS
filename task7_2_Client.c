#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

#define FIFO_REQ  "/tmp/fifo_req_4"
#define FIFO_RESP "/tmp/fifo_resp_4"
#define MAX_BUF   1024

int main(void) {
    char buf[MAX_BUF];
    printf("Клиент: введите строку: ");
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        fprintf(stderr, "Ошибка чтения ввода\n");
        return 1;
    }

    int fd_req = open(FIFO_REQ, O_WRONLY);
    if (fd_req == -1) {
        fprintf(stderr, "open %s: %s (сервер запущен?)\n", FIFO_REQ, strerror(errno));
        return 1;
    }
    int fd_resp = open(FIFO_RESP, O_RDONLY);
    if (fd_resp == -1) {
        fprintf(stderr, "open %s: %s\n", FIFO_RESP, strerror(errno));
        close(fd_req);
        return 1;
    }

    size_t len = strlen(buf);
    if (write(fd_req, buf, len) != (ssize_t)len) {
        fprintf(stderr, "write: %s\n", strerror(errno));
        close(fd_req); close(fd_resp);
        return 1;
    }

    char resp[64];
    ssize_t n = read(fd_resp, resp, sizeof(resp) - 1);
    if (n < 0) {
        fprintf(stderr, "read: %s\n", strerror(errno));
        close(fd_req); close(fd_resp);
        return 1;
    }
    resp[n] = '\0';

    printf("Клиент: количество символов = %s\n", resp);

    close(fd_req);
    close(fd_resp);
    return 0;
}