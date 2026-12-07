#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUFFER_SIZE 4096
#if !defined(_POSIX_VERSION) || _POSIX_VERSION < 200809L
#error "Требуется поддержка POSIX.1-2008 (_POSIX_VERSION >= 200809L)"
#endif

void print_usage(const char* progname) {
    fprintf(stderr, "Использование: %s [-n N] [-c N] [-q] [файл...]\n", progname);
    fprintf(stderr, "  -n N  вывести последние N строк (по умолчанию 10)\n");
    fprintf(stderr, "  -c N  вывести последние N байт\n");
    fprintf(stderr, "  -q    не выводить заголовки с именами файлов\n");
}

int tail_lines(int fd, long n) {
    if (n <= 0) return 0;


    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        perror("lseek");
        return -1;
    }

    long lines_found = 0;
    off_t pos = file_size;
    char buf[BUFFER_SIZE];
    int found_start = 0;

    while (pos > 0 && lines_found <= n) {
        off_t read_size = (pos > BUFFER_SIZE) ? BUFFER_SIZE : pos;
        pos -= read_size;

        if (lseek(fd, pos, SEEK_SET) == -1) {
            perror("lseek");
            return -1;
        }
        ssize_t bytes_read = read(fd, buf, read_size);
        if (bytes_read == -1) {
            perror("read");
            return -1;
        }

        for (ssize_t i = bytes_read - 1; i >= 0; i--) {
            if (buf[i] == '\n') {
                lines_found++;
                if (lines_found == n + 1) {
                    pos += i + 1;
                    found_start = 1;
                    break;
                }
            }
        }
        if (found_start) break;
    }

    if (!found_start) pos = 0;

    if (lseek(fd, pos, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }

    ssize_t bytes_read;
    while ((bytes_read = read(fd, buf, BUFFER_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buf, bytes_read) != bytes_read) {
            perror("write");
            return -1;
        }
    }
    if (bytes_read == -1) {
        perror("read");
        return -1;
    }
    return 0;
}

int tail_bytes(int fd, long n) {
    if (n <= 0) return 0;

    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        perror("lseek");
        return -1;
    }

    off_t start_pos = (file_size > n) ? file_size - n : 0;
    if (lseek(fd, start_pos, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }

    char buf[BUFFER_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buf, BUFFER_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buf, bytes_read) != bytes_read) {
            perror("write");
            return -1;
        }
    }
    if (bytes_read == -1) {
        perror("read");
        return -1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    long lines = 10;
    long bytes = -1;
    int quiet = 0;
    int opt;

    while ((opt = getopt(argc, argv, "n:c:q")) != -1) {
        switch (opt) {
        case 'n':
            lines = strtol(optarg, NULL, 10);
            if (lines < 0) lines = 0;
            break;
        case 'c':
            bytes = strtol(optarg, NULL, 10);
            if (bytes < 0) bytes = 0;
            break;
        case 'q':
            quiet = 1;
            break;
        default:
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    int file_count = argc - optind;
    int exit_status = EXIT_SUCCESS;

   
    if (file_count == 0) {
        if (bytes >= 0) {
            if (tail_bytes(STDIN_FILENO, bytes) != 0) exit_status = EXIT_FAILURE;
        }
        else {
            if (tail_lines(STDIN_FILENO, lines) != 0) exit_status = EXIT_FAILURE;
        }
        return exit_status;
    }

    for (int i = optind; i < argc; i++) {
        const char* filename = argv[i];
        int fd = open(filename, O_RDONLY);
        if (fd == -1) {
            fprintf(stderr, "%s: %s: %s\n", argv[0], filename, strerror(errno));
            exit_status = EXIT_FAILURE;
            continue;
        }

        if (!quiet && file_count > 1) {
            if (i > optind) write(STDOUT_FILENO, "\n", 1);
            printf("==> %s <==\n", filename);
        }

        if (bytes >= 0) {
            if (tail_bytes(fd, bytes) != 0) exit_status = EXIT_FAILURE;
        }
        else {
            if (tail_lines(fd, lines) != 0) exit_status = EXIT_FAILURE;
        }

        if (close(fd) == -1) {
            perror("close");
            exit_status = EXIT_FAILURE;
        }
    }

    return exit_status;
}