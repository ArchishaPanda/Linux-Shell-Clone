#include "headers.h"

void change_directory(char* buffer)
{
    if(chdir(buffer)!=0)
    {
        fprintf(stderr,"\033[33m");
        perror("Error in changing directory");
        fprintf(stderr,"\033[0m");
        return;
    }
    printf("%s\n",buffer);
}

void warp(char* input,char* home_for_terminal,char* prev_dir)
{    
    int length=strlen(input);
    char* new_directory=(char*)malloc(sizeof(char)*(length-3));
    new_directory[0]='/';
    int i;
    for(i=5;i<length;i++)
    {
        new_directory[i-4]=input[i];
    }
    new_directory[i-4]='\0';
    
    //Get current directory
    long int size = PATH_MAX;
    char* buffer = (char*)malloc(sizeof(char)*size);
    getcwd(buffer,size);

    if(strcmp(new_directory,"/..")==0)
    {
        if(chdir("..")!=0)
        {
            fprintf(stderr,"\033[33m");
            perror("Error in changing directory\n");
            fprintf(stderr,"\033[0m");
            return;
        }
        getcwd(buffer,size);
        printf("%s\n",buffer);
    }
    else if(strcmp(new_directory,"/-")==0)
    {
        if(chdir(prev_dir)!=0)
        {
            printf("\033[33m");
            printf(":OLDPWD not set\n");
            printf("\033[0m");
            return;
        }
        getcwd(buffer,size);
        printf("%s\n",buffer);
    }

    else if(strcmp(new_directory,"/.")==0)
    {
        getcwd(buffer,size);
        printf("%s\n",buffer);
    }

    else if(strcmp(new_directory,"/~")==0 || strcmp(new_directory,"/")==0)
    {
        if(chdir(home_for_terminal)!=0)
        {
            fprintf(stderr,"\033[33m");
            perror("Error in changing directory\n");
            fprintf(stderr,"\033[0m");
            return;
        }
        getcwd(buffer,size);
        printf("%s\n",buffer);
    }

    else
    {
        strcat(buffer,new_directory);
        change_directory(buffer);        
    }    
}

void master_warp(char* input,char* home_for_terminal,char* prev_dir)
{
    int number_of_tokens = 0;

    char input_copy[strlen(input)];
    strcpy(input_copy,input);


    char* token = strtok(input," ");
    while(token != NULL)
    {
        number_of_tokens++;
        token = strtok(NULL," ");
    }

    if(number_of_tokens==1)
    {
        warp("warp ~",home_for_terminal,prev_dir);
        return;
    }

    char** arguments=(char**)malloc(sizeof(char*)*number_of_tokens+1);
    for(int i=0;i<number_of_tokens;i++)
    {
        arguments[i]=(char*)malloc(sizeof(char)*(PATH_MAX+1));
    }

    int index=0;
    char* token1 = strtok(input_copy," ");
    while(token1 != NULL)
    {
        strcpy(arguments[index++],token1);
        token1 = strtok(NULL," ");
    }

    char task[PATH_MAX+1];
    strcpy(task,"warp ");
    for(int i=1;i<number_of_tokens;i++)
    {
        strcat(task,arguments[i]);
        warp(task,home_for_terminal,prev_dir);
        strcpy(task,"warp ");
    }
}
