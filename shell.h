#ifndef SHELL_H
#define SHELL_H

void execute_builtin(char **args);
void parse_input(char *input, char **args);
int count_pipes(char **args);
void execute_pipeline(char **args);

#endif
