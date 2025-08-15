#include "headers.h"

int count_tokens(char* input)
{
    int no_of_tokens=0;
    char* str = strtok_r(input," ",&input);
    while(str!=NULL)
    {
        no_of_tokens++;
        str = strtok_r(NULL," ",&input);
    }
    return no_of_tokens;
}

char** parse_command(char* input)
{
    char* input_cpy = (char*)malloc(sizeof(char)*(strlen(input)+1));
    strcpy(input_cpy,input);

    int no_of_tokens = count_tokens(input);

    char** comp = (char**)malloc(sizeof(char*)*(no_of_tokens+1));
    for(int i=0;i<no_of_tokens+1;i++)
    {
        comp[i] = (char*)malloc(sizeof(char)*100);
    }

    char* strc = strtok_r(input_cpy," ",&input_cpy);
    int i = 0;
    while(strc!=NULL)
    {
        strcpy(comp[i++],strc);
        strc = strtok_r(NULL," ",&input_cpy);
    }
    return comp;
}

void ping(char* input)
{
    char* input_copy = (char*)malloc(sizeof(char)*(strlen(input)+5));
    strcpy(input_copy,input);
    
    int no_of_tokens = count_tokens(input);

    if(no_of_tokens>3)
    {
        printf("\033[33m");
        printf("Error: Too  many arguments to ping\n");
        printf("\033[0m");
        return;
    }

    char** comp = parse_command(input_copy);

    int pid = atoi(comp[1]);
    if(pid==0 && strcmp(comp[1],"0")!=0)
    {
        printf("\033[33m");
        printf("Error: Second argument of ping must be a valid pid\n");
        printf("\033[0m");
        return;
    }
    int signal = atoi(comp[2]) % 32;
    if(signal==0 && strcmp(comp[2],"0")!=0)
    {
        printf("\033[33m");
        printf("Error: Third argument of ping must be a valid signal id\n");
        printf("\033[0m");
        return;
    }

    if(pid <0 || signal<0)
    {
        printf("\033[33m");
        printf("Error: pid and signal cannot be negetive\n");
        printf("\033[0m");
        return;
    }
    // printf("%d %d\n",pid,signal);
    if(kill(pid,signal)<0)
    {
        fprintf(stderr,"\033[33m");
        perror("Error ");
        fprintf(stderr,"\033[0m");
        return;
    }
    printf("Sent signal %d to process with pid %d\n", signal, pid);
    free(input_copy);
}
