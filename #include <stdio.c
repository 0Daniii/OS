#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

/*Write a C program with the following specification:

Program input: one or more filenames supplied as command-line arguments.
For each filename (in the same order given) the program counts the number of words in that file.
Define a word as a contiguous sequence of non‑whitespace characters separated by whitespace.
Program output: print the word counts for the files in order, separated by spaces (or spaces and a trailing newline).
No other output should be printed.
Example:

Command:
./a.out file1 file2 file3
If file1 contains 3 words, file2 contains 2 words, and file3 contains 5 words, program output:
3 2 5*/

int main(int argc, char *argv[])
{
     if (argc <2) return 1;

    for (int i = 1; i < argc; ++i)
    {
        char state = 0; // 0 = outside a word, 1 = inside a word
        int word_count = 0; 
        char *c=argv[i];
        int ch;
        file  *f=fopen(c,"r");
        while ((ch = fgetc(f)) != EOF) 
        {
            if (isspace(ch)) 
            {
                state = 0; // outside a word
            } 
            else 
            {
                if (state == 0) 
                {
                    word_count += 1; // start of a new word
                    state = 1; // inside a word
                }
            }
        }
        printf("%d", word_count);
        if (i < argc - 1)
            printf(" ");
     
    }

}