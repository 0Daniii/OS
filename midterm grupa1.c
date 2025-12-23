/*#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    if (argc < 2) return 0;

    for (int i = 1; i < argc; ++i) {
        int pid = fork(); 
        if (pid == 0) {
        
            char *s = argv[i];
            size_t len = strlen(s);
            for (size_t j = 0; j < len; ++j) {
                unsigned char ch = (unsigned char)s[j];
                if (ch >= 'a' && ch <= 'z') 
                ch = ch - ('a' - 'A');
                putchar(ch);
            }
            if (i < argc - 1) putchar(' ');
            _exit(0);
        } else {
    
            waitpid(pid, NULL, 0);
        }
    }

    putchar('\n');
    return 0;
} */
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 2) return 0;
    for (int i = 1; i < argc; ++i) {
        char *s = argv[i];
        int len = strlen(s);
        for (int j = 0; j < len; ++j) {
            unsigned char ch = (unsigned char)s[j];
            if (ch >= 'a' && ch <= 'z') ch -= ('a' - 'A');
            putchar(ch);
        }
        if (i < argc - 1) putchar(' ');
    }
    putchar('\n');
    return 0;
}