Лаба 2

gcc - std = c11 - Wall - Wextra - o fileinfo fileinfo.c
. / fileinfo / etc / passwd


gcc - std = c11 - Wall - Wextra - o change_ctime change_ctime.c

# Создаём тестовый файл
echo "test" > testfile.txt

# Запускаем демонстрацию
. / change_ctime testfile.txt


Лаба 3
gcc - std = c11 - Wall - Wextra - o mytail mytail.c

# Вывести последние 5 строк файла
. / mytail - n 5 file.txt

# Вывести последние 100 байт
. / mytail - c 100 file.txt

# Работа в конвейере(без заголовков)
cat file.txt | . / mytail - n 3

# Несколько файлов(с заголовками)
. / mytail - n 2 file1.txt file2.txt

# Подавить заголовки
. / mytail - q - n 2 file1.txt file2.txt


Лаба 4
gcc - std = c11 - Wall - o pidinfo pidinfo.c
. / pidinfo

/* Midnight Commander */
execl("/usr/bin/mc", "mc", (char*)NULL);

/* MATE Terminal */
execl("/usr/bin/mate-terminal", "mate-terminal", (char*)NULL);

/* GNOME Terminal */
execl("/usr/bin/gnome-terminal", "gnome-terminal", (char*)NULL);

/* Простой ls с аргументами */
execl("/bin/ls", "ls", "-la", "/tmp", (char*)NULL);

gcc - std = c11 - Wall - o runprog runprog.c
. / runprog

ЛАба 5

gcc - std = c11 - Wall - o mykill mykill.c
. / mykill - 9 12345
. / mykill - SIGTERM 12345


gcc - std = c11 - Wall - o convert_and_archive convert_and_archive.c
. / convert_and_archive russian.txt archive.tar



#!/bin/bash
# Компиляция всех лабораторных работ №7–№10
set - e

CC = ${ CC:-gcc }
CFLAGS_BASE = "-std=c11 -Wall -Wextra -Wpedantic -O2"
CFLAGS_PTHREAD = "$CFLAGS_BASE -pthread"

echo "=== Лабораторная №7 ==="
$CC $CFLAGS_BASE pipe_w_wc.c - o pipe_w_wc
$CC $CFLAGS_BASE fifo_server.c - o fifo_server
$CC $CFLAGS_BASE fifo_client.c - o fifo_client

echo "=== Лабораторная №8 ==="
$CC $CFLAGS_BASE prime_client.c - o prime_client
$CC $CFLAGS_BASE prime_server.c - o prime_server

echo "=== Лабораторная №9 ==="
$CC $CFLAGS_PTHREAD threads_demo.c - o threads_demo
$CC $CFLAGS_PTHREAD sum_positive.c - o sum_positive

echo "=== Лабораторная №10 ==="
$CC $CFLAGS_PTHREAD bees.c - o bees

echo "Все программы собраны."



