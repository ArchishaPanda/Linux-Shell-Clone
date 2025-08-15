#include "headers.h"

int extra_input = 0;

char* trim(char* str)
{
    long long int length=strlen(str);
    //Remove leading spaces
    long long int start=0;
    while(str[start]=='\t' || str[start]==' ')
    {
        start++;
    }
    //Remove trailing spaces
    long long int end = length-1;
    while(str[end]=='\t' || str[end]==' ')
    {
        end--;
    }
    char* trimmed_str =(char*)malloc(sizeof(char)*length+1);
    long long int index=0;
    for(long long int i=start;i<=end;i++)
    {
        if(str[i]!=' ' && str[i]!='\t')
        {
            trimmed_str[index++]=str[i];
        }
        //only one space
        else if(str[i]!=str[i+1])
        {
            trimmed_str[index++]=str[i];
        }
        else
        {
            trimmed_str[index++]=str[i++];
            while(str[i+1]==' ' || str[i+1]=='\t')
            {
                i++;
                continue;
            }
        }
    }
    trimmed_str[index]='\0';

    return trimmed_str;
}

int check_for_and(char* str)
{
    int length=strlen(str);
    int i;
    int count=0;
    for(i=0;i<length;i++)
    {
        if(str[i]=='&')
        {
            count++;
        }
    }
    return count;
}
int Input(char* input,char* home_for_terminal,char** commands,int index,pid_t shell_pid)
{
    int token_size = 1024;
    char delimiters[]=";&";

    char* input_copy=(char*)malloc(strlen(input)*sizeof(char));
    strcpy(input_copy,input);
    char* token= strtok_r(input_copy,delimiters,&input_copy);     

    
    long long int number_of_tokens=0;
    long long int token_length;
    while(token!=NULL)
    {
        //We have the token
        token=strtok_r(NULL,delimiters,&input_copy);              
        number_of_tokens++;
    }
    char** all_tokens = (char**)malloc(sizeof(char*)*(number_of_tokens+1));
    int all_token_index = 0;

    for(int i=0;i<number_of_tokens;i++)
    {
        all_tokens[i]=(char*)malloc(sizeof(char)*token_size);
    }
    
    char* t=strtok_r(input,";",&input);
    while(t!=NULL)
    {
        int and=check_for_and(t);
        int done=and;

        char* to = strtok_r(t,"&",&t);
        while(to!=NULL)
        {
            strcpy(all_tokens[all_token_index],trim(to));
            if(done>0)
            {
                strcat(all_tokens[all_token_index]," &");
                done--;
            }            
            all_token_index++;
            to = strtok_r(NULL,"&",&t);
        }
        t = strtok_r(NULL,";",&input);
    }
    
    for(int i=0;i<number_of_tokens;i++)
    {        
        extra_input = handle_requests(all_tokens[i],home_for_terminal,commands,index,shell_pid);
    }
    return extra_input;
}