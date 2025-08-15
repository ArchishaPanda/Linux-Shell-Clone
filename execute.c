#include "headers.h"
int number_of_tokens(char* full_command)
{
    int count = 0;
    int length = strlen(full_command);

    int mainindex = 0;
    while(mainindex<length)
    {
        if(full_command[mainindex]=='"' || full_command[mainindex]=='\'')
        {
            mainindex++;
            while(mainindex<length && full_command[mainindex]!='"' && full_command[mainindex]!='\'')
            {
                mainindex++;
            }
            count++;
            mainindex++;
        }
        else
        {
            if(full_command[mainindex]==' ' || mainindex==length-1)
            {
                count++;
            }
            mainindex++;
        }
    }
    return count;
}

char** extract_command(char* full_command)
{
    int count=number_of_tokens(full_command);
    
    char** args=(char**)malloc(sizeof(char*)*(count+1));
    for(int i=0;i<count+1;i++)
    {
        args[i]=(char*)malloc(sizeof(char)*4096);
        memset(args[i],'\0',4096);
    }

    int argsindex= 0;
    int subcommandindex = 0;

    int length = strlen(full_command);

    int mainindex = 0;
    while(mainindex<length)
    {
        if(full_command[mainindex]=='"' || full_command[mainindex]=='\'')
        {
            mainindex++;
            while(mainindex<length && full_command[mainindex]!='"' && full_command[mainindex]!='\'')
            {
                args[argsindex][subcommandindex++] = full_command[mainindex];
                mainindex++;
            }
            argsindex++;
            mainindex++;
            subcommandindex=0;
        }
        else
        {
            while(mainindex!=length && full_command[mainindex]!=' ')
            {
                args[argsindex][subcommandindex++] = full_command[mainindex];
                mainindex++;
            }
            argsindex++;
            mainindex++;
            subcommandindex=0;
        }
    }
    args[argsindex] = NULL;

    if(strncmp(args[argsindex-1],"&",1)==0)
    {
        args[argsindex-1]=NULL;
    }
    return args;
}

int execute(char* command)
{   
    int extra_exec = 0;
    int length = strlen(command);
    int background=0;
    
    if(command[length-1]=='&')
    background = 1;
    
    char** args = extract_command(command);      
    
    if(background == 0)
    {
        pid_t pid=fork();  
        foreground_pid = pid;    

        if(pid==-1)
        {
            fprintf(stderr,"\033[33m");
            perror("Error in forking");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        
        else if(pid==0)
        {
            execvp(args[0],args);
            printf("\033[33m");          
            printf("'%s' is not a valid command\n",args[0]);
            printf("\033[0m");
            return 0;
        }
        else
        {
            int status;        

            struct timespec start_time, end_time;
            int execution_time;

            clock_gettime(CLOCK_MONOTONIC, &start_time);

            waitpid(pid, &status, WUNTRACED);

            clock_gettime(CLOCK_MONOTONIC, &end_time);

            if(WIFEXITED(status))
            {
                execution_time = (end_time.tv_sec - start_time.tv_sec) +(end_time.tv_nsec - start_time.tv_nsec) / 1.0e9;
                if(execution_time>2)
                {
                    char* home_for_terminal = (char*)malloc(sizeof(char)*(PATH_MAX+1));    
                    getcwd(home_for_terminal,PATH_MAX+1);

                    strcat(args[0]," : ");

                    char execution_time_str[10];
                    sprintf(execution_time_str,"%d",execution_time);
                    strcat(execution_time_str,"s");

                    strcat(args[0], execution_time_str);
                    prompt(home_for_terminal,args[0]);
                    extra_exec = 1;
                }
            }
            else
            {
                printf("\033[33m");
                printf("Process terminated abruptly\n");
                printf("\033[0m");
            }
            foreground_pid = -1;
        }        
    }
    else
    {
        
        pid_t pid=fork(); 
        add_bg_process(args[0],pid);

        if(pid==-1)
        {
            fprintf(stderr,"\033[33m");
            perror("Error in forking");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        else if(pid==0)
        {
            execvp(args[0],args);
            printf("\033[33m");
            printf("'%s' is not a valid command\n",args[0]);
            printf("\033[0m");
            return 0;
        }
        else
        {
            printf("%d\n",pid);
            return 0;
        }
    }
    return extra_exec;
}