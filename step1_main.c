/*#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv) {

    if (argc < 3) return 1;


    size_t total = 0;
    for (int i = 2; i < argc; ++i) 
    {
    total += strlen(argv[i]);
    }
    char *buf = malloc(total + 1);
    char *p = buf;

    for (int i = 2; i < argc; ++i)
 {
        size_t n = strlen(argv[i]);
        memcpy(p, argv[i], n);
        p += n;
    }

    buf[total] = '\0';

    pid_t pid = fork();
    if (pid == 0) 
    {

        FILE *f = fopen(argv[1], "w");
        fwrite(buf, 1, total, f);
        fclose(f);
        _exit(0);
    } else 
    {
     
        waitpid(pid, NULL, 0);
        FILE *f = fopen(argv[1], "r");
        char tmp[4096];
        size_t r;
        while ((r = fread(tmp, 1, sizeof tmp, f)) > 0) 
        {
            fwrite(tmp, 1, r, stdout);
        }
        fclose(f);
    }

    free(buf);
    return 0;
} */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 3) return 1; /* need filename + at least one word */

    /* build concatenated string (no spaces) */
    size_t total = 0;
    for (int i = 2; i < argc; ++i) total += strlen(argv[i]);

    char *buf = malloc(total + 1);
    char *p = buf;
    for (int i = 2; i < argc; ++i) {
        size_t n = strlen(argv[i]);
        memcpy(p, argv[i], n);
        p += n;
    }
    buf[total] = '\0';

    /* write to file */
    FILE *f = fopen(argv[1], "w");
    fwrite(buf, 1, total, f);
    fclose(f);

    /* read file and print to stdout */
    f = fopen(argv[1], "r");
    char tmp[4096];
    size_t r;
    while ((r = fread(tmp, 1, sizeof tmp, f)) > 0) {
        fwrite(tmp, 1, r, stdout);
    }
    fclose(f);

    free(buf);
    return 0;
}