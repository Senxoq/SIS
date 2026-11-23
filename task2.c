#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

static void show_ctime(const char *tag, const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        fprintf(stderr, "stat: %s\n", strerror(errno));
        return;
    }
    char buf[64];
    struct tm *tm_info = localtime(&st.st_ctim.tv_sec);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("%s ctime: %s.%09ld\n", tag, buf, st.st_ctim.tv_nsec);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <путь_к_файлу>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *path = argv[1];

    show_ctime("До изменения   ", path);

    struct stat st;
    if (stat(path, &st) == -1) {
        fprintf(stderr, "stat: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    /* Косвенное изменение st_ctime: chmod с теми же правами всё равно
       обновляет inode и, следовательно, st_ctime */
    mode_t new_mode = st.st_mode & 07777;
    if (chmod(path, new_mode) == -1) {
        fprintf(stderr, "chmod(%s): %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    show_ctime("После chmod    ", path);

    printf("\nПримечание: st_ctime обновлён ядром как побочный эффект chmod().\n"
           "Прямого системного вызова для установки st_ctime в POSIX не существует.\n");

    return EXIT_SUCCESS;
}
