#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_REQ  "/tmp/fifo_req_4"
#define FIFO_RESP "/tmp/fifo_resp_4"
#define MAX_BUF   1024

int main(void) {
    if (mkfifo(FIFO_REQ, 0666) == -1 && errno != EEXIST) {
        fprintf(stderr, "mkfifo %s: %s\n", FIFO_REQ, strerror(errno));
        return 1;
    }
    if (mkfifo(FIFO_RESP, 0666) == -1 && errno != EEXIST) {
        fprintf(stderr, "mkfifo %s: %s\n", FIFO_RESP, strerror(errno));
        return 1;
    }

    printf("Сервер: ожидаю клиента...\n");
    fflush(stdout);

    int fd_req = open(FIFO_REQ, O_RDONLY);
    if (fd_req == -1) {
        fprintf(stderr, "open %s: %s\n", FIFO_REQ, strerror(errno));
        return 1;
    }
    int fd_resp = open(FIFO_RESP, O_WRONLY);
    if (fd_resp == -1) {
        fprintf(stderr, "open %s: %s\n", FIFO_RESP, strerror(errno));
        close(fd_req);
        return 1;
    }

    char buf[MAX_BUF];
    ssize_t n = read(fd_req, buf, sizeof(buf) - 1);
    if (n < 0) {
        fprintf(stderr, "read: %s\n", strerror(errno));
        close(fd_req); close(fd_resp);
        return 1;
    }
    buf[n] = '\0';

    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';
        n--;
    }

    printf("Сервер: получена строка \"%s\" (длина %zd)\n", buf, n);
    fflush(stdout);

    char resp[64];
    int len = snprintf(resp, sizeof(resp), "%zd", n);
    if (write(fd_resp, resp, len) != len) {
        fprintf(stderr, "write: %s\n", strerror(errno));
        close(fd_req); close(fd_resp);
        return 1;
    }

    close(fd_req);
    close(fd_resp);
    unlink(FIFO_REQ);
    unlink(FIFO_RESP);
    printf("Сервер: завершён, FIFO удалены.\n");
    return 0;
}