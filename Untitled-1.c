// fork_file_rw.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename> <content...>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) { // child: write concatenated args (no spaces) to file
        int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("open (child)");
            _exit(1);
        }
        for (int i = 2; i < argc; ++i) {
            size_t len = strlen(argv[i]);
            ssize_t w = write(fd, argv[i], len);
            if (w < 0) {
                perror("write (child)");
                close(fd);
                _exit(1);
            }
        }
        close(fd);
        _exit(0);
    } else { // parent: wait for child, then read file and print to STDOUT
        int status;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid");
            return 1;
        }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            fprintf(stderr, "Child failed\n");
            return 1;
        }

        int fd = open(filename, O_RDONLY);
        if (fd < 0) {
            perror("open (parent)");
            return 1;
        }
        char buf[4096];
        ssize_t r;
        while ((r = read(fd, buf, sizeof(buf))) > 0) {
            ssize_t w = write(STDOUT_FILENO, buf, r);
            if (w < 0) {
                perror("write (stdout)");
                close(fd);
                return 1;
            }
        }
        if (r < 0) perror("read (parent)");
        close(fd);
    }
    return 0;
}