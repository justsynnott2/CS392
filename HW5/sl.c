/* 
Justin Synnnott
I pledge my honor that I have abided by the Stevens Honor System 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

#define RDEND 0
#define WREND 1

int main(int argc, char** argv){
    
    DIR* dp;
    struct dirent dir;
    struct stat info;

    if(argc != 2){
        fprintf(stderr, "Too many arguments, correct format: ./sl <DIRECTORY>");
        exit(1);
    }
    
    //Checks if files exists
    if(stat(argv[1], &info) == -1){
        fprintf(stderr, "Permission denied. %s cannot be read.", argv[1]);
        exit(1);
    }

    //Checks if file is a directory
    if(S_ISDIR(info.st_mode) == 0){
        fprintf(stderr, "The first argument has to be a directory.");
        exit(1);
    }

    //Checks if directory can be read
    if((dp = opendir(argv[1])) == NULL){
        fprintf(stderr, "Permission denied. %s cannot be read.", argv[1]);
        exit(1);
    }

    int pipe1[2];
    int pipe2[2];

    if(pipe(pipe1) == -1 || pipe(pipe2) == -1){
        fprintf(stderr, "Pipe failed.");
        exit(EXIT_FAILURE);
    }

    pid_t ls_pid = fork();
    if(ls_pid == -1){
        fprintf(stderr, "Fork failed.");
        exit(EXIT_FAILURE);
    }
    else if(ls_pid == 0){
        //Connect pipe1 to stdout and execute ls
        close(pipe1[RDEND]);
        if(dup2(pipe1[WREND], STDOUT_FILENO) == -1){
            fprintf(stderr, "dup2 failed.");
            exit(EXIT_FAILURE);
        }
        close(pipe1[WREND]);
        execlp("ls", "ls", "-1ai", argv[1], NULL);
        fprintf(stderr, "Error: ls failed.");
        exit(EXIT_FAILURE);
    }
    else{
        pid_t sort_pid = fork();
        if(sort_pid == -1){
            fprintf(stderr, "Fork failed.");
            exit(EXIT_FAILURE);
        }
        else if(sort_pid == 0){
            //Connect pipe1 to stdin
            close(pipe1[WREND]);
            if(dup2(pipe1[RDEND], STDIN_FILENO) == -1){
                fprintf(stderr, "dup2 failed.");
                exit(EXIT_FAILURE);
            }
            close(pipe1[RDEND]);

            //Connect pipe2 to stdout and execute sort
            close(pipe2[RDEND]);
            if(dup2(pipe2[WREND], STDOUT_FILENO) == -1){
                fprintf(stderr, "dup2 failed.");
                exit(EXIT_FAILURE);
            }
            close(pipe2[WREND]);

            execlp("sort", "sort", NULL);
            fprintf(stderr, "Error: sort failed.");
            exit(EXIT_FAILURE);
        }
        else{
            close(pipe1[RDEND]);
            close(pipe1[WREND]);
            close(pipe2[WREND]);

            //Opens pipe to be read from output 
            FILE* output = fdopen(pipe2[RDEND], "r");
            int file_count = 0;
            char buffer[5000];

            //Traverse line by line through output until end is reached
            while((fgets(buffer, sizeof(buffer), output)) != NULL){
                printf("%s", buffer);
                file_count++;
            }
            
            close(pipe2[WREND]);
            printf("Total files: %d\n", file_count);

            //Waits for children to finish
            wait(NULL);
            wait(NULL);

        }
    }

    return 0;

}