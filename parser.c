#include <string.h>
#include "shell.h"

void parse_input(char *input, char **args){
	int i = 0;
	
	char *token = strtok(input, " ");
	
	while(token != NULL){
		args[i] = token;
		i++;
		token = strtok(NULL, " ");
	}
	
	args[i] = NULL;
}

int find_pipe(char **args){
	for(int i=0; args[i] != NULL; i++){
		if(strcmp(args[i], "|") == 0){
			return i;
		}
	}

	return -1;
}
