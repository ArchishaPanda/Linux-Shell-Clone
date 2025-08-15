#include "headers.h"
 
char prev_dir[PATH_MAX];
char prev_dir_peek[PATH_MAX];
int handle_requests(char* input,char* home_for_terminal,char** commands,int index,pid_t shell_pid)
{
    int extra_hr = 0;   
    int * redir_present = count(input);
    int n = count_pipes(input);
     
    if(n==-1)
    {
        printf("\033[33m");
        printf("Invalid use of pipe\n");
        printf("\033[0m");
    }
    else if(n>0)
    {
        pipes(input,home_for_terminal,commands,index,shell_pid);
    }
    
    else if(redir_present[0]>0 || redir_present[1]>0 || redir_present[2]>0)
    {
        if(redir_present[2]>0)
        {
            redirection(input,home_for_terminal,commands,index,1,shell_pid);
        }
        else
        {
            redirection(input,home_for_terminal,commands,index,0,shell_pid);
        }           
    }

    else if(strncmp(input,"warp",4)==0)
    {
        if(input[5]!='-')
        {
            getcwd(prev_dir,PATH_MAX);
        }       
        master_warp(input,home_for_terminal,prev_dir);
    }   

    else if(strncmp(input,"peek",4)==0)
    {    
        peek(input,home_for_terminal,prev_dir);
    }    

    else if(strncmp(input,"pastevents execute",18)==0)
    {
        handle_requests(pastevents_execute(commands,input),home_for_terminal,commands,index,shell_pid);
    }    

    else if(strncmp(input,"pastevents purge",16)==0)
    pastevents_purge(commands);

    else if(strcmp(input,"pastevents")==0)
    pastevents(commands,index);  

    else if(strncmp(input,"seek",4)==0)
    seek_master(input);

    else if(strncmp(input,"proclore",8)==0)
    {
        proclore(input);
    } 
    else if(strcmp(input,"activities")==0)
    {
        activities();
    }  

    else if(strncmp(input,"iMan",4)==0)
    {
        iMan(input);
    }  

    else if(strncmp(input,"neonate",7)==0)
    {
        neonate(input);
    }
    else if(strncmp(input,"ping",4)==0)
    {
        ping(input);
    }

    else if(strncmp(input,"bg",2)==0)
    {
        bg(input);
    }

    else if(strncmp(input,"fg",2)==0)
    {
        fg(input);
    }
    
    else
    {
        if(strcmp(input,"error")==0)
        {
            return 0;
        }
        extra_hr = execute(input);        
    }
    return extra_hr;    
}