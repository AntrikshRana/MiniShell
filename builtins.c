#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void execute_builtin(char **args){

        if(strcmp(args[0], "cd") == 0){

                char *path;

                if(args[1] == NULL){
                        path = getenv("HOME");
                }
                else if(strcmp(args[1], "~") == 0){
                        path = getenv("HOME");
                }
                else{
                        path = args[1];
                }

                if(chdir(path) != 0){
                        perror("cd");
                }
        }

        else if(strcmp(args[0], "pwd") == 0){
                char cwd[1024];

                if(getcwd(cwd, sizeof(cwd)) != NULL){
                        printf("%s\n", cwd);
                }
                else{
                        perror("pwd");
                }
        }
}
