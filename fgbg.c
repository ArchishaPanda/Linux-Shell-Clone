#include "headers.h"

int extract_pid(char*input)
{
    int i=0;
    while(input[i]!=' ')
    {
        i++;
        continue;
    }

    i++;
    int index = 0;
    char num[10];
    while(input[i]!='\0')
    {
        num[index++]=input[i];
        i++;
    }
    return atoi(num);
}

void bg(char* input)
{
    int pid = extract_pid(input);
    int flag = 0;

    for(int bgindex = 0;bgindex<15;bgindex++)
    {
        if(pid==bg_process[bgindex].pid)
        {
            flag = 1;      
            if (kill(pid, SIGCONT) == -1) 
            {
                fprintf(stderr,"\033[33m");
                perror("kill");
                fprintf(stderr,"\033[0m");
                return;
            }
            else
            {
                printf("Process with pid %d resumed in background\n",pid);
            }
        }
    }
    if(flag==0)
    {
        printf("\033[33m");
        printf("No such process found\n");
        printf("\033[0m");
        return;
    }
}

void fg(char* input)
{
    int pid = extract_pid(input);
    foreground_pid = pid;
    
    if (kill(pid, SIGCONT) == -1) 
    {
        // fprintf(stderr,"\033[33m");
        // perror("kill");
        // fprintf(stderr,"\033[0m");
        printf("\033[33m");
        printf("No such process found\n");
        printf("\033[0m");
        return;
    }

    printf("Process with pid %d brought to foreground\n",pid);

    // Wait for the process to finish
    int status;
    if (waitpid(pid, &status, WUNTRACED) == -1) 
    {
        fprintf(stderr,"\033[33m");
        perror("waitpid");
        fprintf(stderr,"\033[0m");
        return;
    }
    removeBackgroundProcess(pid);
}
