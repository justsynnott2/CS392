/*
Justin Synnott
I pledge my honor that I have abided by the Stevens Honor System
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <pwd.h>
#include <dirent.h>
#include <stdint.h>
#include <ctype.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>

#define BLUE        "\x1b[34;1m"
#define DEFAULT     "\x1b[0m"

volatile sig_atomic_t interrupted = 0;

void sigint_handler(int sig){
    interrupted = 1;
}

char** split_input(char* input){

    int index = 0;
    const char space[2] = " ";
    char* tokens;
    char** args = malloc(sizeof(char*) * sizeof(input) + 1);
    
    //Loop through each token and add the string to the args char* array and then null terminate it
    tokens = strtok(input, space);
    while(tokens != NULL){
        args[index] = tokens;
        index++;
        tokens = strtok(NULL, space);
    }
    args[index] = NULL;

    //Removes the newline character from the last string of args
    if(index > 0){
        size_t last_len = strlen(args[index-1]);
        args[index-1][last_len-1] = '\0';
    }

    return args;

}

//Counts the input's number of arguements
int count_args(char** args){

    int count = 0;
    for(int i = 0; args[i] != NULL; i++)
        count++;
    return count;

}

int cmpr(const void* a, const void* b){
    return (*(int*)a - *(int*)b);
}

void command(int argc, char** argv){

    if(interrupted){
        interrupted = 0;
        printf("\n");
        return;
    }

    //CD COMMAND START
    if(strcmp(argv[0], "cd") == 0){
        if(argc > 2)
            fprintf(stderr, "Error: Too many arguments to cd.\n");
        else if(argc == 2 && strcmp(argv[1], "~")){
            if(chdir(argv[1]) == -1)
                fprintf(stderr, "Error: Cannot change directory to %s. %s.\n", argv[1], strerror(errno));
        }
        else{
            uid_t uid = getuid();
            struct passwd* pwuid = getpwuid(uid);
            if(pwuid == NULL){
                fprintf(stderr, "Error: Cannot get passwd entry. %s.\n", strerror(errno));
            }
            else{
                if(chdir(pwuid->pw_dir) == -1)
                    fprintf(stderr, "Error: Cannot change directory to %s. %s.\n", argv[1], strerror(errno));
            }
        }
    }
    //CD COMMAND END

    //EXIT COMMAND START
    else if(strcmp(argv[0], "exit") == 0){
        if(argc > 1)
            fprintf(stderr, "Error: Too many arguments to exit.\n");
        else exit(EXIT_SUCCESS);
    }
    //EXIT COMMAND END

    //PWD COMMAND START
    else if(strcmp(argv[0], "pwd") == 0){
        if(argc > 1)
            fprintf(stderr, "Error: Too many arguments to pwd.\n");
        else{
            char cwd[PATH_MAX];
            if(getcwd(cwd, sizeof(cwd)) == NULL)
                fprintf(stderr, "Error: Cannot get current working directory. %s.\n", strerror(errno));
            printf("%s\n", cwd);
        }
    }
    //PWD COMMAND END

    //LF COMMAND START
    else if(strcmp(argv[0], "lf") == 0){
        if(argc > 1)
            fprintf(stderr, "Error: Too many arguments to lf.\n");
        else{
            DIR* dp;
            struct dirent* dir;
            if((dp = opendir(".")) != NULL){
                while((dir = readdir(dp)) != NULL){
                    if(strcmp(dir->d_name, ".") != 0 && strcmp(dir->d_name, "..") != 0)
                        printf("%s\n", dir->d_name);
                }
                closedir(dp);
            }
        }
    }
    //LF COMMAND END

    //LP COMMAND START
    else if(strcmp(argv[0], "lp") == 0){
        if(argc > 1)
            fprintf(stderr, "Error: Too many arguments to lp.\n");
        else{
            DIR* dp;
            struct dirent* dir;
            int pids[1000];
            int index = 0;

            chdir("/proc");
            if((dp = opendir("/proc")) != NULL){
                while((dir = readdir(dp)) != NULL){
                    if(isdigit(dir->d_name[0]) != 0){
                        pids[index] = atoi(dir->d_name);
                        index++;
                    }
                }
                closedir(dp);
            }

            qsort(pids, index, sizeof(int), cmpr);
            
            for(int i = 0; i < index; i++){
                char pid[PATH_MAX];
                sprintf(pid, "%d", pids[i]);
                chdir(pid);
                
                struct passwd* pwd;
                struct stat st;

                stat(".", &st);
                pwd = getpwuid(st.st_uid);
                
                FILE* file = fopen("cmdline", "r");
                char cmdline[PATH_MAX];
                fgets(cmdline, sizeof(cmdline), file);

                printf("%d %s %s\n", pids[i], pwd->pw_name, cmdline);

                chdir("..");

            }

        }
    }
    //LP COMMAND END

    //ELSE CONDITION
    else{
        pid_t pid = fork();
        if(pid < 0)
            fprintf(stderr, "Error: fork() failed. %s.\n", strerror(errno));
        else if(pid == 0){
            execvp(argv[0], argv);
            fprintf(stderr, "Error: exec() failed. %s.\n", strerror(errno));
        }
        else{
            int stat;
            waitpid(pid, &stat, 0);
        }
        
    }
}

int main(int argc, char** argv){

    if(argc != 1){
        fprintf(stderr, "ERROR: minishell takes no arguements -> ./minishell");
        exit(EXIT_FAILURE);
    }

    char cwd[PATH_MAX];
    while(1){

        struct sigaction siga;
        siga.sa_handler = sigint_handler;
        if(sigaction(SIGINT, &siga, NULL) == -1){
            fprintf(stderr, "Error: Cannot register signal handler. %s.\n", strerror(errno));
            exit(EXIT_FAILURE);
        }

        if(interrupted){
            interrupted = 0;
            printf("\n");
            continue;
        }

        //Gets current directory
        if(getcwd(cwd, sizeof(cwd)) == NULL){
            fprintf(stderr, "Error: Cannot get current working directory. %s.\n", strerror(errno));
            exit(EXIT_FAILURE);
        }

        printf("%s[%s]%s> ", BLUE, cwd, DEFAULT);
        
        char cmd[100];
        fgets(cmd, sizeof(cmd), stdin);

        char** args = split_input(cmd);
        int num_args = count_args(args);
        
        command(num_args, args);

        free(args);

    }

}