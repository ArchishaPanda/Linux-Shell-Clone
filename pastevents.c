#include "headers.h"

void pastevents(char** commands,int index)
{
    int i = index;
    for(int count=0;count<15;count++)
    {
        if(strcmp(commands[i],"0")!=0)
        printf("%s\n",commands[i]);

        if(i==14)
        i = 0;
        else
        i++;        
    }
}

void pastevents_purge(char** commands)
{
    for(int i=0;i<15;i++)
    {
        strcpy(commands[i],"0");    
    }
}


char* pastevents_execute(char** commands,char* input)
{
    char* last_token=(char*)malloc(sizeof(char)*4);
    char* token=strtok_r(input," ",&input);
    while(token!=NULL)
    {        
        strcpy(last_token,token);        
        token = strtok_r(NULL," ",&input);
    }
    int index=atoi(last_token);

    if(index>15 || index<1)
    {
        printf("\033[33m");
        printf("Invalid Index\n");
        printf("\033[0m");
        return "error";
    }

    if(strcmp(commands[index-1],"0")==0)
    {
        printf("\033[33m");
        printf("Invalid Index\n");
        printf("\033[0m");
        return "error";
    }
    return  commands[index-1];
}