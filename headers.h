#ifndef HEADERS_H_
#define HEADERS_H_

#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <sys/resource.h>
#include <fcntl.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <curl/curl.h>
#include <termios.h>
#include <errno.h>
#include <signal.h>


#include "prompt.h"
#include "input.h"
#include "warp.h"
#include "peek.h"
#include "pastevents.h"
#include "execute.h"
#include "proclore.h"
#include "seek.h"
#include "redirection.h"
#include "pipes.h"
#include "activities.h"
#include "iMan.h"
#include "neonate.h"
#include "ping.h"
#include "fgbg.h"

#define max_number_of_background_processes 20

struct BackgroundProcess
{
    pid_t pid;
    char command[1000];
};


extern struct BackgroundProcess bg_process[max_number_of_background_processes];
extern char prev_dir[PATH_MAX];
extern int foreground_pid;

int handle_requests(char* input,char* home_for_terminal,char** commands,int index,pid_t shell_pid);
void add_bg_process(char* command, pid_t pid);
void removeBackgroundProcess(pid_t pid) ;
void check_process_completion(struct BackgroundProcess* bg_process);


#endif