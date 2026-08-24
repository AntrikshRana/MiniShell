#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "shell.h"

void execute_pipeline(char **args)
{
    int pipe_count = count_pipes(args);
    int command_count = pipe_count + 1;

    int previous_pipe_read = -1;

    pid_t pids[100];

    int command_start = 0;
    int pid_index = 0;

    for(int command = 0; command < command_count; command++){

        int pipefd[2];
        if(command < command_count - 1){

            if(pipe(pipefd) == -1){
                perror("pipe");
                return;
            }
        }

        int command_end = command_start;

        while(args[command_end] != NULL &&
              !(strcmp(args[command_end], "|") == 0)){
            command_end++;
        }

        if(args[command_end] != NULL){
            args[command_end] = NULL;
        }

        pid_t pid = fork();

        if(pid < 0){
            perror("fork");
            return;
        }

        if(pid == 0){
            if(previous_pipe_read != -1){

                if(dup2(previous_pipe_read, STDIN_FILENO) < 0){
                    perror("dup2");
                    exit(1);
                }
            }

            if(command < command_count - 1){

                if(dup2(pipefd[1], STDOUT_FILENO) < 0){
                    perror("dup2");
                    exit(1);
                }
            }

            if(previous_pipe_read != -1){
                close(previous_pipe_read);
            }

            if(command < command_count - 1){
                close(pipefd[0]);
                close(pipefd[1]);
            }

            execvp(args[command_start], &args[command_start]);

            perror("Command Failed");
            exit(1);
        }

        pids[pid_index++] = pid;

        if(previous_pipe_read != -1){
            close(previous_pipe_read);
        }

        if(command < command_count - 1){

            close(pipefd[1]);

            previous_pipe_read = pipefd[0];
        }

        command_start = command_end + 1;
    }

    for(int i = 0; i < pid_index; i++){
        waitpid(pids[i], NULL, 0);
    }
}
