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

int count_pipes(char ** args){
	int count=0;

	for(int i=0; args[i]!=NULL; i++){
		if(strcmp(args[i], "|") == 0){
			count++;
		}
	}

	return count++;
}
