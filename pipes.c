#include "headers.h"
int count_pipes(char* input)
{
    int length = strlen(input);
    int count = 0;
    for(int i=0;i<length;i++)
    {
        if(input[i]=='|')
        {
            if(i<length-1 && input[i+1]!='|')
            count++;

            else if(i<length-1 && input[i+1]=='|')
            return -1;

            else if(i==length-1)
            return -1;
        }
    }
    return count;
}

char** all_commands(char* input,int count_pipes)
{
    char** torun=(char**)malloc(sizeof(char*)*(count_pipes+2));
    for(int i=0;i<count_pipes+2;i++)
    {
        torun[i]=(char*)malloc(sizeof(char)*10000);
    }

    int arr_index=0;
    char* c = strtok_r(input,"|",&input);
    //Handle nothing to left of first pipe
    

    while(c!=NULL)
    {
        // printf("%s;\n",c);
        if(strcmp(c," ")==0)
        {
            // printf("\033[33m");
            // printf("Invalid use of pipe\n");
            // printf("\033[0m");
            return NULL;
        }

        strcpy(torun[arr_index++],trim(c));
        c = strtok_r(NULL,"|",&input);
    }
    return torun;
}

int pipes(char* input,char* home_for_terminal,char** commands,int index,pid_t shell_pid)
{
    if(input[0]=='|')
    {
        printf("\033[33m");
        printf("Invalid use of pipe\n");
        printf("\033[0m");
        return 0;
    }

    int original_stdin = dup(STDIN_FILENO);
    int original_stdout = dup(STDOUT_FILENO);
    int ret_value;


    int no_of_pipes = count_pipes(input);
    char** torun = all_commands(input,no_of_pipes);

    if(torun==NULL)
    {
        printf("\033[33m");
        printf("Invalid use of pipe\n");
        printf("\033[0m");
        return 0;
    }

    int pipe_fd[2];
    pid_t child_pid;

    if(pipe(pipe_fd)==-1)
    {
        printf("\033[33m");
        printf("Error in creating pipe\n");
        printf("\033[0m");
        return 0;
    }
    
    dup2(pipe_fd[1],STDOUT_FILENO);  
    close(pipe_fd[1]);

    int * redir_present = count(torun[0]);
    int redir = 0;
    for(int h=0;h<strlen(torun[0]);h++)
    {
        if(check_for_redir_sym(torun[0][h])==1)
        {
            redir = 1;
            break;
        }
    }   

    if(redir==1)
    {
        if(redir_present[2]>0)
        {
            redirection(torun[0],home_for_terminal,commands,index,1,shell_pid);
        }
        else
        {
            redirection(torun[0],home_for_terminal,commands,index,0,shell_pid);
        } 
    } 
    else
    {
        Input(torun[0],home_for_terminal,commands,index,shell_pid);
    }      

    dup2(pipe_fd[0], STDIN_FILENO);
    close(pipe_fd[0]);



    for(int i=1;i<=no_of_pipes-1;i++)
    {
        if(pipe(pipe_fd)==-1)
        {
            printf("\033[33m");
            printf("Error in creating pipe\n");
            printf("\033[0m");
            return 0;
        }

        

        dup2(pipe_fd[1], STDOUT_FILENO);
        close(pipe_fd[1]);       


        redir_present = count(torun[i]);
        redir = 0;
        for(int h=0;h<strlen(torun[i]);h++)
        {
            if(check_for_redir_sym(torun[i][h])==1)
            {
                redir = 1;
                break;
            }
        }   

        if(redir==1)
        {
            if(redir_present[2]>0)
            {
                redirection(torun[i],home_for_terminal,commands,index,1,shell_pid);
            }
            else
            {
                redirection(torun[i],home_for_terminal,commands,index,0,shell_pid);
            }  
        } 
        else
        {
            Input(torun[i],home_for_terminal,commands,index,shell_pid);
        }      
        dup2(pipe_fd[0], STDIN_FILENO);
        close(pipe_fd[0]);
    }

    //last process start
        
    dup2(original_stdout, STDOUT_FILENO);
    redir_present = count(torun[no_of_pipes]);
    redir = 0;
    for(int h=0;h<strlen(torun[no_of_pipes]);h++)
    {
        if(check_for_redir_sym(torun[no_of_pipes][h])==1)
        {
            redir = 1;
            break;
        }
    }   

    if(redir==1)
    {
        if(redir_present[2]>0)
        {
            ret_value = redirection(torun[no_of_pipes],home_for_terminal,commands,index,1,shell_pid);
        }
        else
        {
            ret_value = redirection(torun[no_of_pipes],home_for_terminal,commands,index,0,shell_pid);
        }  
    } 
    else
    {
        ret_value = Input(torun[no_of_pipes],home_for_terminal,commands,index,shell_pid);
    }        
    dup2(original_stdin, STDIN_FILENO); 

    //last process end 
     
    return ret_value;
}