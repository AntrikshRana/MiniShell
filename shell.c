#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#include "shell.h"

int main(){
	
	char input[1024];

	while(1){
		printf("miniShell$ ");
		fflush(stdout);

		fgets(input, sizeof(input), stdin);

		input[strcspn(input, "\n")] = '\0';

		char *args[100];
		parse_input(input, args);

		// pipe needs to be handeled before the fork()
		int pipe_pos = find_pipe(args);
		if(pipe_pos != -1){
			int pipefd[2];

			if(pipe(pipefd) == -1){
				perror("pipe");
				continue;
			}
			// To split the command into two
			args[pipe_pos] = NULL;

			char **left = args;
			char **right = &args[pipe_pos + 1];

			// first child
			pid_t pid1 = fork();
			if(pid1 < 0){
				perror("fork");
				close(pipefd[0]);
				close(pipefd[1]);
				continue;
			}

			if(pid1 == 0){
				close(pipefd[0]);

				if(dup2(pipefd[1], STDOUT_FILENO) < 0){
					perror("dup2");
					exit(1);
				}
				close(pipefd[1]);

				execvp(left[0],left);

				perror("Command Failed");
				exit(1);
			}

			//Second Child
			pid_t pid2 = fork();
			if(pid2 < 0){
				perror("fork");
				close(pipefd[0]);
				close(pipefd[1]);
				waitpid(pid1, NULL, 0);
				continue;
			}

			if(pid2 == 0){
				close(pipefd[1]);

				if(dup2(pipefd[0], STDIN_FILENO) < 0){
					perror("dup2");
					exit(1);
				}
				close(pipefd[0]);
				execvp(right[0], right);

				perror("Command Failed");
				exit(1);
			}

			// Parent
			close(pipefd[0]);
			close(pipefd[1]);

			waitpid(pid1, NULL, 0);
			waitpid(pid2, NULL, 0);

			continue;
		}	

		if(args[0] == NULL){
			continue;
		}

		if(strcmp(args[0], "exit") == 0){
			break;
		}

		if(strcmp(args[0], "cd") == 0 || strcmp(args[0], "pwd") == 0){
			execute_builtin(args);
			continue;
		}

		// Checking for output redirection
		int redirect_in = 0;
		int redirect_out = 0;
		int append_out = 0;

		char *input_file = NULL;
		char *output_file = NULL;

		for(int j=0; args[j] != NULL; j++){
			if(strcmp(args[j], ">") == 0){
				redirect_out = 1;

				if(args[j+1] == NULL){
					printf("miniShell: missing output file\n");
					redirect_out = 0;
					break;
				}

				output_file = args[j+1];

				args[j] = NULL;
				break;
			}

			else if(strcmp(args[j], ">>") == 0){
				append_out = 1;

				if(args[j+1] == NULL){
					printf("miniShell: missing output file\n");
					append_out = 0;
					break;
				}

				output_file = args[j+1];
				args[j] = NULL;

				break;
			}
			else if(strcmp(args[j], "<") == 0){
				redirect_in = 1;

				if(args[j+1] == NULL){
					printf("miniShell: missing input file");
					redirect_in = 0;
					break;
				}

				input_file = args[j+1];
				args[j] = NULL;

				break;
			}
		}

		pid_t pid = fork();

		if(pid < 0){
			perror("Fork Failed");
		}

		else if(pid == 0){
			// Child process
			
			if(redirect_in){

				int fd = open(input_file, O_RDONLY);

				if(fd < 0){
					perror("open");
					exit(1);
				}

				if(dup2(fd, STDIN_FILENO) < 0){
					perror("dup2");
					close(fd);
					exit(1);
				}
				close(fd);
			}
			
			if(redirect_out || append_out){

				int flags;
				if(redirect_out){
					flags = O_WRONLY | O_CREAT | O_TRUNC;
				}
				else if(append_out){
					flags = O_WRONLY | O_CREAT | O_APPEND;
				}

				int fd = open(output_file,flags,0644);

				if(fd < 0){
					perror("open");
					exit(1);
				}

				// stdout -> file
				if(dup2(fd, STDOUT_FILENO) < 0){
					perror("dup2");
					close(fd);
					exit(1);
				}

				close(fd);
			}
			// Execute command
			execvp(args[0],args);

			perror("Command Failed");
			exit(1);
		}

		else{
			waitpid(pid, NULL, 0);
		}
	}
	return 0;
}
