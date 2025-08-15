#include "headers.h"

#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_GREEN "\x1b[32m"

int number_of_flags;
int dir_flag;
int file_flag;
int e_flag;
int count_words;
int file_found=0;

void set_flags(char** command_in_pieces)
{
    for(int i=0;i<10;i++)
    {
        if(strcmp(command_in_pieces[i],"-d")==0)
        {
            dir_flag=1;
        }
        else if(strcmp(command_in_pieces[i],"-f")==0)
        {
            file_flag=1;
        }
        else if(strcmp(command_in_pieces[i],"-e")==0)
        {
            e_flag=1;
        }
    }
    return;
}
char** break_command(char* input)
{
    char** command_in_pieces = (char**)malloc(sizeof(char*)*10);
    for(int i=0;i<10;i++)
    {
        command_in_pieces[i]=(char*)malloc(sizeof(char)*1024);
    }

    char* token= strtok_r(input," ",&input);
    int index=0;
    while(token!=NULL)
    {
        if(token[0] == '-')
        number_of_flags++;

        count_words++;
        strcpy(command_in_pieces[index++],token);
        token=strtok_r(NULL," ",&input);
    }
    return command_in_pieces;
}
void seek_master(char* input)
{
    dir_flag=0;
    e_flag=0;
    file_flag=0;
    number_of_flags=0;
    count_words=0;

    char** command_in_pieces = break_command(input);
    set_flags(command_in_pieces);

    if(number_of_flags>0 && dir_flag==0 && e_flag==0 && file_flag==0)
    {
        printf("\033[33m");
        printf("Invalid flags!\n");
        printf("\033[33m");
        return;
    }

    char* search_name = (char*)malloc(sizeof(char)*1024);
    char* dir_name = (char*)malloc(sizeof(char)*1024);

    strcpy(search_name,command_in_pieces[number_of_flags+1]);
    if(count_words==number_of_flags+2)
    strcpy(dir_name,"");
    else
    strcpy(dir_name,command_in_pieces[number_of_flags+2]);

    seek(dir_name,search_name); 
    if(file_found==0)
    {
        printf("No matches found!\n");
    } 
    file_found=0; 
}


int Print_Directories(char* dir_name,struct dirent** namelist,char* search_name,int count)
{
    char name[PATH_MAX];
    int len=strlen(search_name);
    int countd=0;
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")==0 || strcmp(namelist[i]->d_name,"..")==0)
        {
            continue;
        }
        else if(namelist[i]->d_type == DT_DIR)
        {
            strcat(dir_name,"/");
            strcat(dir_name,namelist[i]->d_name);
            seek(dir_name,search_name);
            if(strncmp(search_name,namelist[i]->d_name,len)==0)
            {
                printColored(namelist[i]->d_name,ANSI_COLOR_BLUE);
                printf("\n");
                strcpy(name,namelist[i]->d_name);
                file_found=1;
                countd++;
            }            
        }        
    }
    if(countd==1 && e_flag==1)
    {
        char buffer[PATH_MAX+1];
        getcwd(buffer,PATH_MAX+1);
        strcat(buffer,"/");
        strcat(buffer,name);
        
        if(chdir(buffer)==-1)
        {
            printf("\033[33m");
            printf("Missing permissions for task!");
            printf("\033[0m");
        }
    }
    return countd;
}

int Print_Files(struct dirent** namelist,char* search_name,int count)
{
    int countf=0;
    char name[PATH_MAX];
    int len=strlen(search_name);
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")==0 || strcmp(namelist[i]->d_name,"..")==0)
        {
            continue;
        }
        else if(strncmp(search_name,namelist[i]->d_name,len)==0 && namelist[i]->d_type == DT_REG)
        {
            printColored(namelist[i]->d_name,ANSI_COLOR_GREEN);
            printf("\n");
            strcpy(name,namelist[i]->d_name);
            file_found=1;
            countf++;
        }        
    }
    if(e_flag==1 && countf==1)
    {
        FILE* fp;
        fp=fopen(name,"r");
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), fp) != NULL) 
        {
            printf("%s", buffer);
        }
        printf("\n");
        fclose(fp);
    }
    return countf;
}

void seek(char* dir_name,char* search_name)
{
    static int file_found=0;
    if(dir_flag == 1 && file_flag==1)
    {
        printf("Invalid flags!\n");
        return;
    }       

    if(strcmp(dir_name,"")==0)
    getcwd(dir_name,1024);
    

    struct dirent** namelist;
    int count=scandir(dir_name,&namelist,NULL,alphasort);

    

    if(dir_flag==1)
    {
        int x = Print_Directories(dir_name,namelist,search_name,count);
    }
    else if(file_flag==1)
    {
        int y= Print_Files(namelist,search_name,count);
    }
    else
    {
        int x=Print_Directories(dir_name,namelist,search_name,count);
        int y=Print_Files(namelist,search_name,count);
    }

}