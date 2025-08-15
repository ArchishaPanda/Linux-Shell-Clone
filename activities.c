#include "headers.h"

void activities()
{
    for(int i=0;i<20;i++)
    {
        struct BackgroundProcess ptr = bg_process[i];
        int pid = ptr.pid;

        if(pid != 100000)
        {
            char statusPath[256];
            snprintf(statusPath,sizeof(statusPath),"/proc/%d/status",pid);

            FILE* statusFile = fopen(statusPath,"r");
            if(statusFile == NULL)
            {
                fprintf(stderr,"\033[33m");
                perror("Error opening status file");
                fprintf(stderr,"\033[0m");
                return;
            }

            char line[1024];
            while(fgets(line,sizeof(line),statusFile))
            {
                if(strncmp(line,"State:",6)==0)
                {
                    char state[3];
                    sscanf(line + 7, "%2s", state);
                    if(strcmp(state,"T")==0)
                    {
                        printf("%d : %s - Stopped\n",ptr.pid,ptr.command);
                    }
                    else
                    {
                        printf("%d : %s - Running\n",ptr.pid,ptr.command);
                    }
                }
            }            
        }        
    }
}

