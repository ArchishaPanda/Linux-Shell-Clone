#include "headers.h"

void proclore(char* command)
{
    char* token;
    token=strtok(command," ");

    char* processid;
    processid = strtok(NULL," ");

    

    if(processid==NULL)
    {
        pid_t pid = getpid();
        printf("pid : %d\n",pid);

        char status[100];
        snprintf(status,sizeof(status),"/proc/%d/status", pid);
        pid_t tc_pgid = tcgetpgrp(STDIN_FILENO);
        FILE* file = fopen(status,"r");
        if(file != NULL)
        {
            char line[100];
            while (fgets(line, sizeof(line), file) != NULL)
            {
                if (strncmp(line, "State:", 6) == 0)
                {                    
                    if(pid == tc_pgid)
                    {
                        char* process_state=(char*)malloc(sizeof(char)*100);
                        // strcpy(process_state,(line+7)[0]);
                        process_state[0]=(line+7)[0];
                        process_state[1]='+';
                        printf("process status : %s\n", process_state);
                    }
                    else
                    {
                        printf("process status : %c\n", (line + 7)[0]);
                    }
                    
                    break;
                }
            }
            fclose(file);
        }
        else
        {
            fprintf(stderr,"\033[33m");
            perror("Failed to open status file");
            fprintf(stderr,"\033[0m");
        }

        pid_t pgid = getpgid(pid);
        printf("Process group : %d\n",pgid);

        struct rusage usage;
        if(getrusage(RUSAGE_SELF,&usage) == 0)
        {
            printf("Virtual memory : %ld\n",usage.ru_maxrss);
        }
        else
        {
            fprintf(stderr,"\033[33m");
            perror("Failed to get resource usage");
            fprintf(stderr,"\033[0m");
        }

        char exepath[1024];
        ssize_t len = readlink("/proc/self/exe",exepath, sizeof(exepath)-1);
        if(len != -1)
        {
            exepath[len] = '\0';
            printf("executable Path : %s\n",exepath);
        }
        else
        {
            fprintf(stderr,"\033[33m");
            perror("Failed to get executable path");
            fprintf(stderr,"\033[0m");
        }
    }
    else
    {
        int pid=atoi(processid);
        printf("pid : %d\n",pid);
        

        char status[100];
        snprintf(status,sizeof(status),"/proc/%d/status", pid);
        pid_t tc_pgid = tcgetpgrp(STDIN_FILENO);
        FILE* file = fopen(status,"r");
        if(file != NULL)
        {
            char line[100];
            while (fgets(line, sizeof(line), file) != NULL)
            {
                if (strncmp(line, "State:", 6) == 0)
                {
                    if(pid == tc_pgid)
                    {
                        char* process_state=(char*)malloc(sizeof(char)*100);
                        process_state[0]=(line+7)[0];
                        printf("process status : %s+\n", process_state);
                    }
                    
                    else
                    printf("process status : %c\n", (line + 7)[0]);
                    break;
                }
            }
            fclose(file);
        }
        else
        {
            fprintf(stderr,"\033[33m");
            perror("Failed to open status file");
            fprintf(stderr,"\033[0m");
        }

        pid_t pgid = getpgid(pid);
        printf("Process group : %d\n",pgid);

        if(file!=NULL)
        {
            unsigned long virtual_memory_size;
            fscanf(file,"%lu",&virtual_memory_size);
            printf("Virtual memory : %lu\n", virtual_memory_size);
        }
        else
        {
            printf("\033[33m");
            printf("Failed to get virtual memory size\n");
            printf("\033[0m");
        }
       
        
        char exepath[1024];
        snprintf(exepath, sizeof(exepath), "/proc/%d/exe", pid);

        char resolvedPath[1024];
        ssize_t len = readlink(exepath, resolvedPath, sizeof(resolvedPath) - 1);

        if(len!=-1)
        {
            resolvedPath[len]='\0';
            printf("executable Path : %s\n", resolvedPath);
        }
        else 
        {
            fprintf(stderr,"\033[33m");
            perror("Failed to get executable path");
            fprintf(stderr,"\033[0m");
        }
    }
}