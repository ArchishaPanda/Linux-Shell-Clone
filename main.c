#include "headers.h"
struct BackgroundProcess bg_process[max_number_of_background_processes];
int num_bg_process = 0;
pid_t shell_pid;
int foreground_pid = -1;
char* home_for_terminal;

int check_pastevent(char* input)
{
    if (strstr(input, "pastevents") != NULL)
    {
        return 1;
    }
    return 0;
}

int check_pastevent_purge(char* input)
{
    if (strstr(input, "pastevents purge") != NULL)
    {
        return 1;
    }
    return 0;
}

int comparator_for_sorting_bgprocess(const void* a,const void* b)
{
    struct BackgroundProcess p1 = *((struct BackgroundProcess*)a);
    struct BackgroundProcess p2 = *((struct BackgroundProcess*)b);

    if(p1.pid<p2.pid)
    {
        return -1;
    }
    else if(p1.pid>p2.pid)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
void add_bg_process(char* command, pid_t pid)
{
    if(num_bg_process<max_number_of_background_processes)
    {
        struct BackgroundProcess newnode;
        strcpy(newnode.command,command);
        newnode.pid = pid;

        bg_process[num_bg_process++] = newnode;
    }
    else
    {
        printf("\033[33m");
        printf("Maximum number of background processes reached.\n");
        printf("\033[0m");
    }
    qsort(bg_process,20,sizeof(struct BackgroundProcess),comparator_for_sorting_bgprocess);
}

void removeBackgroundProcess(pid_t pid) 
{
    for (int i = 0; i < num_bg_process; i++) {
        if (bg_process[i].pid == pid) 
        {
            for (int j = i; j < num_bg_process - 1; j++) {
                bg_process[j] = bg_process[j + 1];
            }
            num_bg_process--;
            break;
        }
    }
}

void check_process_completion(struct BackgroundProcess* bg_process)
{
    int pid;
    int status; 
    for(int i=0;i<num_bg_process;i++)
    {
        pid = bg_process[i].pid;
        pid_t result = waitpid(pid, &status, WNOHANG);

        if(result == -1)
        {
            // fprintf(stderr,"\033[33m");
            // perror("Waitpid failed");
            // fprintf(stderr,"\033[0m");
            // return;
            continue;
        }
        else if(result == 0)
        {
            // Still running
            // return;
            continue;
        }
        else
        {
            if(WIFEXITED(status))
            {
                printf("%s exited normally (%d)\n",bg_process[i].command,pid);
                removeBackgroundProcess(pid);
                continue;
            }
            else if (WIFSIGNALED(status))
            {
                printf("%s exited abnormally (%d)\n",bg_process[i].command,pid);
                removeBackgroundProcess(pid);
                continue;
            }
        }
    }
}

int Add_To_History(char** commands,char* input,int count)
{
    if(count==15)
    count = 0;
    
    int flag=1;

    if(strlen(input)>=10 && (strncmp(input,"pastevents",10)==0) || (strncmp(input,"pastevents purge",16)==0))
    {
        flag=0;
    }    

    if(count==0 && (strncmp(input,"pastevents",10)!=0))
    strcpy(commands[count++],input); 


    if(strcmp(commands[count-1],input)!=0 && flag!=0)
    {
        strcpy(commands[count++],input); 
    }

    if(count==15 || strncmp(commands[count-1],"pastevents purge",16)==0)
    {
        count=0;
    }
    
    return count;
   
}

void handleCtrlC(int sig) 
{            
    if(foreground_pid>0)
    {
        printf("\nSending SIGINT to foreground process (PID %d)\n", foreground_pid);
        kill(foreground_pid, SIGINT);
        foreground_pid = -1;
        return;
    }
    else 
    {
        // No foreground process running, continue with the remaining code
        
        printf("\nNo foreground process running, continuing...\n");
        signal(SIGINT,handleCtrlC);
    }  
    // getchar();    
}

void handleCtrlZ(int sig) 
{
    
    if(foreground_pid>0)
    {
        char statusPath[256];
        snprintf(statusPath,sizeof(statusPath),"/proc/%d/status",foreground_pid);

        FILE* statusFile = fopen(statusPath,"r");
        if(statusFile == NULL)
        {
            fprintf(stderr,"\033[33m");
            perror("Error opening status file");
            fprintf(stderr,"\033[0m");
            return;
        }

        char line[1024];
        char* name=NULL;
        while(fgets(line,sizeof(line),statusFile))
        {
            if(strncmp(line,"Name:",5)==0)
            {
                char *nameStart = line + 5;
                nameStart[strcspn(nameStart, "\n")] = '\0';
                name = strdup(nameStart); // Allocate memory for the name
                break;
            }
        } 
        fclose(statusFile);  
        add_bg_process(name,foreground_pid);
        kill(foreground_pid,SIGTSTP);
        foreground_pid = -1;
        return;
    }   
}

int main()
{  
    signal(SIGINT, handleCtrlC); 
    signal(SIGTSTP, handleCtrlZ); 

    //Initialise pid of all bg process to 100000
    for(int i=0;i<20;i++)
    {
        bg_process[i].pid=100000;
    }

    // Keep accepting commands
    FILE *filePointer;

    shell_pid = getpid();

    
    char** commands=(char**)malloc(sizeof(char*)*16);
    for(int i=0;i<15;i++)
    {
        commands[i]=(char*)malloc(sizeof(char)*4096);
        strcpy(commands[i],"0");
    }


    long long int size = PATH_MAX+1;

    home_for_terminal = (char*)malloc(sizeof(char)*(size));    
    getcwd(home_for_terminal,size);

    int display_prompt = 0;
    int index=0;

    FILE* fp;
    fp=fopen("history.txt","r");
    char buffer[1024];
    int i=0;
    while(fgets(buffer,sizeof(buffer),fp)!=NULL)
    {
        if(buffer[strlen(buffer)-1]=='\n')
        {
            buffer[strlen(buffer)-1]='\0';
        }
        strcpy(commands[i++],buffer);

        if(strcmp(buffer,"0")!=0)
        index++;
    }
    fclose(fp);


    while (1)
    {
        
        // Handle background process   
        check_process_completion(bg_process); 
        
        // Print appropriate prompt with username, systemname and directory before accepting input
        
        if(display_prompt!=1)
        {
            prompt(home_for_terminal,"");
        }
        

        char input[4096];

        //Handle Ctrl+D
        if(fgets(input, 4096, stdin)==NULL)
        {
            printf("Ctrl-D (EOF) detected. Exiting.\n");
            exit(0);
        } 


        if(input[strlen(input)-1]=='\n')
        input[strlen(input)-1]='\0';  
       
        //To check if redirection is there
        int * redir_present = count(input);


        if(check_pastevent(input)!=1 && check_pastevent_purge(input)!=1)
        {
            index = Add_To_History(commands,input,index);
        }        
        
        if(strncmp(input,"exit",4)==0)
        {
            FILE* f;
            f=fopen("history.txt","w");
            for(int i=0;i<15;i++)
            {
                fprintf(f,"%s\n",commands[i]);
            }
            fclose(f);
            exit(0);
        }
        display_prompt = Input(input,home_for_terminal,commands,index,shell_pid);       
    }
}
