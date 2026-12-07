#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>


static int run_with_output(const char* outfile, const char* prog,
    char* const argv[]) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        int fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
            perror("open");
            _exit(127);
        }
        if (dup2(fd, STDOUT_FILENO) == -1) {
            perror("dup2");
            _exit(127);
        }
        close(fd);

        execvp(prog, argv);
      
        fprintf(stderr, "execvp(%s) failed: %s\n", prog, strerror(errno));
        _exit(127);
    }

  
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return -1;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
        return 0;
    return -1;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Использование: %s <входной_файл> <выходной_архив.tar>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* input_file = argv[1];
    const char* archive_name = argv[2];
    const char* utf8_file = "converted_utf8.tmp";

   
    printf("[1/2] Перекодировка %s (cp1251 -> utf-8) -> %s\n",
        input_file, utf8_file);

    char* iconv_argv[] = {
        "iconv",
        "-f", "cp1251",
        "-t", "utf-8",
        (char*)input_file,
        NULL
    };

    if (run_with_output(utf8_file, "iconv", iconv_argv) != 0) {
        fprintf(stderr, "Ошибка перекодировки\n");
        unlink(utf8_file);
        return EXIT_FAILURE;
    }

 
    printf("[2/2] Архивация %s -> %s\n", utf8_file, archive_name);

   
    char* tar_argv[] = {
        "tar",
        "-cf", (char*)archive_name,
        (char*)utf8_file,
        NULL
    };

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        unlink(utf8_file);
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        execvp("tar", tar_argv);
        fprintf(stderr, "execvp(tar) failed: %s\n", strerror(errno));
        _exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        unlink(utf8_file);
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Ошибка архивации\n");
        unlink(utf8_file);
        return EXIT_FAILURE;
    }

  
    unlink(utf8_file);

    printf("Готово: %s\n", archive_name);
    return EXIT_SUCCESS;
}