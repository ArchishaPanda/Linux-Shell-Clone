#include "headers.h"

void prompt(char* home_for_terminal,char* extra) {
    // Do not hardcode the prmopt
    char* username=getlogin();
    if(username==NULL)
    {
        fprintf(stderr,"\033[33m");
        perror("Getting UserName");
        fprintf(stderr,"\033[0m");
    }

    char systemname[HOST_NAME_MAX+1];
    if(gethostname(systemname,sizeof(systemname)) == -1)
    {
        fprintf(stderr,"\033[33m");
        perror("Getting System Name: ");
        fprintf(stderr,"\033[0m");
    }

    char* addition_to_prompt = (char*)malloc(sizeof(char)*(PATH_MAX+1));
    addition_to_prompt[0]='\0';

    char* current_directory=(char*)malloc(sizeof(char)*(PATH_MAX+1));
    getcwd(current_directory,PATH_MAX+1);

    if(strlen(current_directory)<strlen(home_for_terminal))
    {
        strcpy(addition_to_prompt,current_directory);
        printf("\033[1;32m<%s@%s:%s%s> \033[0m", username, systemname, addition_to_prompt, extra);

    }

    else
    {
        long long int length_of_home=strlen(home_for_terminal);
    
        for(int i=length_of_home;current_directory[i]!='\0';i++)
        {
            addition_to_prompt[i-length_of_home]=current_directory[i];
        }
        addition_to_prompt[strlen(current_directory)-length_of_home]='\0';

        printf("\033[1;32m<\033[1;32m\033[1m%s@%s:~%s%s\033[0m\033[1;32m> \033[0m", username, systemname, addition_to_prompt, extra);

    }    
}
