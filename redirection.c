#include "headers.h"
int* count(char* input)
{
    // count[0]- >
    // count[1]- <
    // count[2]- >>

    int* counts = (int*)calloc(3,sizeof(int));
    int length = strlen(input);
    for(int i=0;i<(length-1);i++)
    {
        if(input[i]=='>')
        {
            if(input[i+1]=='>')
            {
                counts[2]++;
                i++;
            }
            else
            {
                counts[1]++;
            }            
        }
        else if(input[i]=='<')
        {
            counts[1]++;
        }
    }
    return counts;
}

int check_for_redir_sym(char a)
{
    if(a=='>' || a=='<')
    return 1;
    else
    return 0;
}

int redirection(char* input,char* home_for_terminal,char** commands,int index,int append,pid_t shell_pid)
{
    int * redir_present = count(input);

    if(redir_present[0]>1 || redir_present[1]>1 || redir_present[2]>1)
    {
        printf("\033[33m");
        printf("Error: Multiple input/output redirections cannot be done\n");
        printf("\033[0m");
        return 0;
    }

    char* command = (char*)malloc(sizeof(char)*1000);
    char* output_file = (char*)malloc(sizeof(1000));
    char* input_file = (char*)malloc(sizeof(1000));

    int counti = 0;
    int counto = 0;
    int counta = 0;

    int ret_value;

    
    // Save the original stdin and stdout file descriptors
    int original_stdin = dup(STDIN_FILENO);
    int original_stdout = dup(STDOUT_FILENO);



    int length = strlen(input);

    int c_index = 0;

    int i = 0;
    while(i<length)
    {
        while(check_for_redir_sym(input[i])!=1)
        {
            command[c_index++] = input[i];
            i++;
        }
        command=trim(command);
    
        if(input[i]=='>')
        {
            counto ++;
            

            int output_index = 0;            
            i++;
            while(check_for_redir_sym(input[i])!=1 && i<length)
            {
                output_file[output_index++] = input[i];
                i++;
            }
            output_file = trim(output_file);
        }

    
        if(input[i]=='<')
        {
            counti++;          

            int input_index = 0;            
            i++;
            while(check_for_redir_sym(input[i])!=1 && i<length)
            {
                input_file[input_index++] = input[i];
                i++;
            }
            input_file = trim(input_file);
        }
    }   
    
    // printf("%s;",command);
    // printf("%s;",output_file);
    // printf("%s",input_file);


    int input_fd, output_fd;

    if(counti>0 && counto==0)         //Check that string is not empty
    {
        // Open input file
        input_fd = open(input_file, O_RDONLY);
        if (input_fd == -1) 
        {
            printf("\033[33m");
            printf("No such input file found\n");
            printf("\033[0m");
            return 0;
        }

        //Redirect STDIN to file
        if (dup2(input_fd, STDIN_FILENO) == -1) 
        {
            printf("\033[33m");
            printf("Error redirecting stdin\n");
            printf("\033[0m");
            return 0;
        }

        close(input_fd);

        //Execute Command
        ret_value = Input(command,home_for_terminal,commands,index,shell_pid);
    }
   
    else if(counto>0 && counti==0)
    {
        // Open output file
        if(append==1)
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        else
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (output_fd == -1) 
        {
            printf("\033[33m");
            printf("Error opening output file\n");
            printf("\033[0m");
            return 0;
        }

        //Redirect STDOUT to file
        if (dup2(output_fd, STDOUT_FILENO) == -1) 
        {
            fprintf(stderr,"\033[33m");
            perror("Error redirecting stdout");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        close(output_fd);
        //Execute Command
        ret_value = Input(command,home_for_terminal,commands,index,shell_pid);        
    }

    else if(counto>0 && counti>0)
    {
        input_fd = open(input_file, O_RDONLY);

        if(append==1)
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        else
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (input_fd == -1) 
        {
            fprintf(stderr,"\033[33m");
            perror("No such input file found");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        //Redirect STDIN to file
        if (dup2(input_fd, STDIN_FILENO) == -1) 
        {
            fprintf(stderr,"\033[33m");
            perror("Error redirecting stdin");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        close(input_fd);

        if (output_fd == -1) 
        {
            fprintf(stderr,"\033[33m");
            perror("Error opening output file");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        //Redirect STDOUT to file
        if (dup2(output_fd, STDOUT_FILENO) == -1) 
        {
            fprintf(stderr,"\033[33m");
            perror("Error redirecting stdout");
            fprintf(stderr,"\033[0m");
            return 0;
        }

        close(output_fd);

        ret_value = Input(command,home_for_terminal,commands,index,shell_pid);  

    }

    // Restore the original stdin and stdout file descriptors
    dup2(original_stdin, STDIN_FILENO);
    dup2(original_stdout, STDOUT_FILENO);
      
    return ret_value;
}
