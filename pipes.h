#ifndef __PIPES_H
#define __PIPES_H

int count_pipes(char* input);
char** all_commands(char* input,int count_pipes);
int pipes(char* input,char* home_for_terminal,char** commands,int index,pid_t shell_pid);

#endif