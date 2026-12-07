#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <time.h>
#include <errno.h>
#include <string.h>

static void print_time(const char *label, struct timespec ts) {
    char buf[64];
    struct tm *tm_info = localtime(&ts.tv_sec);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("%-12s: %s.%09ld\n", label, buf, ts.tv_nsec);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <путь_к_файлу>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct stat st;
    if (stat(argv[1], &st) == -1) {
        fprintf(stderr, "stat(%s): %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    printf("=== Информация о файле: %s ===\n", argv[1]);
    printf("Устройство (st_dev)     : %lu\n", (unsigned long)st.st_dev);
    printf("Inode (st_ino)          : %lu\n", (unsigned long)st.st_ino);
    printf("Режим (st_mode)         : %o (тип: ", st.st_mode);
    switch (st.st_mode & S_IFMT) {
        case S_IFREG:  printf("обычный файл"); break;
        case S_IFDIR:  printf("каталог"); break;
        case S_IFLNK:  printf("символьная ссылка"); break;
        case S_IFCHR:  printf("символьное устройство"); break;
        case S_IFBLK:  printf("блочное устройство"); break;
        case S_IFIFO:  printf("FIFO"); break;
        case S_IFSOCK: printf("сокет"); break;
        default:       printf("неизвестно");
    }
    printf(")\n");
    printf("Жёсткие ссылки (st_nlink): %lu\n", (unsigned long)st.st_nlink);
    printf("UID владельца (st_uid)  : %u\n", st.st_uid);
    printf("GID владельца (st_gid)  : %u\n", st.st_gid);
    printf("Размер (st_size)        : %ld байт\n", (long)st.st_size);
    printf("Блоков выделено (st_blocks): %ld (по 512 байт)\n", (long)st.st_blocks);
    printf("Размер блока I/O (st_blksize): %ld\n", (long)st.st_blksize);

    print_time("atime", st.st_atim);
    print_time("mtime", st.st_mtim);
    print_time("ctime", st.st_ctim);

    /* Информация о файловой системе */
    struct statvfs vfs;
    if (statvfs(argv[1], &vfs) == -1) {
        fprintf(stderr, "statvfs(%s): %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    printf("\n=== Информация о файловой системе ===\n");
    printf("Размер блока (f_bsize)  : %lu байт\n", (unsigned long)vfs.f_bsize);
    printf("Фрагмент (f_frsize)     : %lu байт\n", (unsigned long)vfs.f_frsize);
    printf("Всего блоков (f_blocks) : %lu\n", (unsigned long)vfs.f_blocks);
    printf("Свободно (f_bfree)      : %lu\n", (unsigned long)vfs.f_bfree);
    printf("Доступно (f_bavail)     : %lu\n", (unsigned long)vfs.f_bavail);
    printf("Всего inode (f_files)   : %lu\n", (unsigned long)vfs.f_files);
    printf("Свободно inode (f_ffree): %lu\n", (unsigned long)vfs.f_ffree);
    printf("ID ФС (f_fsid)          : %lu\n", (unsigned long)vfs.f_fsid);
    printf("Макс. имя (f_namemax)   : %lu\n", (unsigned long)vfs.f_namemax);

    return EXIT_SUCCESS;
}
