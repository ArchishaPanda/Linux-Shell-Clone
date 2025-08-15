#ifndef __REDIRECTION_H
#define __REDIRECTION_H

int redirection(char* input,char* home_for_terminal,char** commands,int index,int append,pid_t shell_pid);
int* count(char* input);
int check_for_redir_sym(char a);

#endif