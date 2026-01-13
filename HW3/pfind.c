/* 
Justin Synnott
"I pledge my honor that I have abided by the Stevens Honor System"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>

void pstring_error(char* pstring){
    fprintf(stderr, "Error: Permissions string '%s' is invalid.\n", pstring);
    exit(EXIT_FAILURE);
}

void check_permissions(char* file, char* pstring, struct stat finfo){
    if(S_ISREG(finfo.st_mode)){
        if(!( ((finfo.st_mode & S_IRUSR) && pstring[0] == 'r') 
        || (!(finfo.st_mode & S_IRUSR) && pstring[0] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IWUSR) && pstring[1] == 'w')
        || (!(finfo.st_mode & S_IWUSR) && pstring[1] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IXUSR) && pstring[2] == 'x')
        || (!(finfo.st_mode & S_IXUSR) && pstring[2] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IRGRP) && pstring[3] == 'r')
        || (!(finfo.st_mode & S_IRGRP) && pstring[3] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IWGRP) && pstring[4] == 'w')
        || (!(finfo.st_mode & S_IWGRP) && pstring[4] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IXGRP) && pstring[5] == 'x')
        || (!(finfo.st_mode & S_IXGRP) && pstring[5] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IROTH) && pstring[6] == 'r')
        || (!(finfo.st_mode & S_IROTH) && pstring[6] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IWOTH) && pstring[7] == 'w')
        || (!(finfo.st_mode & S_IWOTH) && pstring[7] == '-') ))
            return;
        if(!( ((finfo.st_mode & S_IXOTH) && pstring[8] == 'x')
        || (!(finfo.st_mode & S_IXOTH) && pstring[8] == '-') ))
            return;
        printf("%s\n", file);
    }
}


void opendir_helper(char* directory, char* pstring){

    DIR* dp;
    struct dirent* dirp;
    struct stat fileinfo;

    dp = opendir(directory);

    while((dirp = readdir(dp)) != NULL){

        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0)
            continue;

        char extendpath[PATH_MAX];
        snprintf(extendpath, sizeof(extendpath), "%s%s", directory, dirp->d_name);

        stat(extendpath, &fileinfo);

        if(S_ISDIR(fileinfo.st_mode)){
            char addslash[PATH_MAX+1];
            char slash[] = "/";
            snprintf(addslash, sizeof(addslash), "%s%s", extendpath, slash);
            opendir_helper(addslash, pstring);
        }

        else if(S_ISREG(fileinfo.st_mode)){
            check_permissions(extendpath, pstring, fileinfo);
        }

    }

    closedir(dp);

}

int main(int argc, char** argv){
    
    char* pstring = argv[2];

    if(strlen(pstring) != 9)
        pstring_error(pstring);

    for(int i = 0; i < strlen(pstring); i += 3){
        if(pstring[i] != 'r' && pstring[i] != '-')
            pstring_error(pstring);
        if(pstring[i+1] != 'w' && pstring[i+1] != '-')
            pstring_error(pstring);
        if(pstring[i+2] != 'x' && pstring[i+2] != '-')
            pstring_error(pstring);
    }

    opendir_helper(argv[1], pstring);

}