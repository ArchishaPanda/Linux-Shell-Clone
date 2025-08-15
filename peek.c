#include "headers.h"

#define ANSI_COLOR_RESET "\x1b[0m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_GREEN "\x1b[32m"

void printColored(const char *text, const char *color) 
{
    printf("%s%s%s", color, text, ANSI_COLOR_RESET);
}

void printPermissions(mode_t mode) 
{
    printf((S_ISDIR(mode)) ? "d" : "-");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
}

void PrintFileInfo(char* filename,struct stat* file_stat)
{
    printPermissions(file_stat->st_mode);
    printf("  ");
    printf("%ld",file_stat->st_nlink);
    printf("  ");

    printf("%-8s", getpwuid(file_stat->st_uid)->pw_name);
    printf("  ");
    printf("%-8s", getgrgid(file_stat->st_gid)->gr_name);
    printf("  ");
    printf("%10ld", (long)file_stat->st_size);
    printf("  ");

    char month[4];
    int day;
    int hour, minute;

    sscanf(ctime(&file_stat->st_mtime), "%*s %s %d %d:%d", month, &day, &hour, &minute);

    printf("%s %d %02d:%02d",month,day,hour,minute);

    printf("  ");

    if (S_ISDIR(file_stat->st_mode)) 
    {
        printColored(filename, ANSI_COLOR_BLUE);
    } 
    else if (file_stat->st_mode & S_IXUSR || file_stat->st_mode & S_IXGRP || file_stat->st_mode & S_IXOTH) 
    {
        printColored(filename, ANSI_COLOR_GREEN);
    } 
    else 
    {
        printf("%s", filename);
    }
    printf("\n");

}

void print_without_hidden_files(struct dirent** namelist,char* path,int count)
{
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")!=0 && strcmp(namelist[i]->d_name,"..")!=0 && namelist[i]->d_name[0]!='.')
        {
            struct stat file_stat;
            char full_path[PATH_MAX];
            snprintf(full_path, sizeof(full_path), "%s/%s", path, namelist[i]->d_name);

            if(lstat(full_path,&file_stat)<0)
            {
                fprintf(stderr,"\033[33m");
                perror("Error with lstat");
                fprintf(stderr,"\033[0m");
                continue;
            }
            if (S_ISDIR(file_stat.st_mode)) 
            {
                printColored(namelist[i]->d_name, ANSI_COLOR_BLUE);
            } 
            else if (file_stat.st_mode & S_IXUSR || file_stat.st_mode & S_IXGRP || file_stat.st_mode & S_IXOTH) 
            {
                printColored(namelist[i]->d_name, ANSI_COLOR_GREEN);
            } 
            else 
            {
                printf("%s", namelist[i]->d_name);
            }
            printf("\n");
        } 
    }    
}

void print_with_hidden_files(struct dirent** namelist,char* path,int count)
{
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")!=0 && strcmp(namelist[i]->d_name,"..")!=0)
        {
            struct stat file_stat;
            char full_path[PATH_MAX];
            snprintf(full_path, sizeof(full_path), "%s/%s", path, namelist[i]->d_name);

            if(lstat(full_path,&file_stat)<0)
            {
                fprintf(stderr,"\033[33m");
                perror("Error with lstat");
                fprintf(stderr,"\033[0m");
                continue;
            }
            if (S_ISDIR(file_stat.st_mode)) 
            {
                printColored(namelist[i]->d_name, ANSI_COLOR_BLUE);
            } 
            else if (file_stat.st_mode & S_IXUSR || file_stat.st_mode & S_IXGRP || file_stat.st_mode & S_IXOTH) 
            {
                printColored(namelist[i]->d_name, ANSI_COLOR_GREEN);
            } 
            else 
            {
                printf("%s", namelist[i]->d_name);
            }
            printf("\n");
        } 
    } 
}

void print_with_hidden_files_with_details(struct dirent** namelist,char* path,int count)
{
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")!=0 && strcmp(namelist[i]->d_name,"..")!=0)
        {
            struct stat file_stat;
            char full_path[PATH_MAX];
            snprintf(full_path, sizeof(full_path), "%s/%s", path, namelist[i]->d_name);

            if(lstat(full_path,&file_stat)<0)
            {
                fprintf(stderr,"\033[33m");
                perror("Error with lstat");
                fprintf(stderr,"\033[0m");
                continue;
            }
            PrintFileInfo(namelist[i]->d_name,&file_stat);
        } 
    }    
}

void print_without_hidden_files_with_details(struct dirent** namelist,char* path,int count)
{
    for(int i=0;i<count;i++)
    {
        if(strcmp(namelist[i]->d_name,".")!=0 && strcmp(namelist[i]->d_name,"..")!=0 && namelist[i]->d_name[0]!='.')
        {
            struct stat file_stat;
            char full_path[PATH_MAX];
            snprintf(full_path, sizeof(full_path), "%s/%s", path, namelist[i]->d_name);

            if(lstat(full_path,&file_stat)<0)
            {
                fprintf(stderr,"\033[33m");
                perror("Error with lstat");
                fprintf(stderr,"\033[0m");
                continue;
            }

            PrintFileInfo(namelist[i]->d_name,&file_stat);
        } 
    }   
}

void print_files(char* path,int a_flag, int l_flag)
{  
    struct dirent** namelist;
    int count=scandir(path,&namelist,NULL,alphasort);

    if(count<0)
    {
        fprintf(stderr,"\033[33m");
        perror("Error with scandir");
        fprintf(stderr,"\033[0m");
        return;
    }
    
    if(a_flag==0 && l_flag==0)
    {
        print_without_hidden_files(namelist,path,count);   
    }
    else if(a_flag!=0 && l_flag==0)
    {
        print_with_hidden_files(namelist,path,count);     
    }
    else if(a_flag==0 && l_flag!=0)
    {
        print_without_hidden_files_with_details(namelist,path,count);
    }
    else if(a_flag!=0 && l_flag!=0)
    {
        print_with_hidden_files_with_details(namelist,path,count);
    }
}

int number_of_token(char* input,char** args)
{
    int count=0;
    char* token=strtok(input," ");
    while(token!=NULL)
    {
        strcpy(args[count],token);
        count++;
        token=strtok(NULL," ");
    }
    return count;
}

void peek(char* input,char* home_for_terminal,char* prev_dir_peek)
{
    char** args=(char**)malloc(sizeof(char*)*5);
    for(int i=0;i<5;i++)
    {
        args[i]=(char*)malloc(sizeof(char)*PATH_MAX);
    }

    int length=strlen(input);
    int a=0;
    int l=0;
    if((input[5]=='-' && input[6]=='a') || (input[8]=='-' && input[9]=='a') || (input[5]=='-' && input[7]=='a') || (input[5]=='-' && input[6]=='a'))
    {
        a=1;
    } 

    if((input[5]=='-' && input[6]=='l')|| (input[8]=='-' && input[9]=='l') || (input[5]=='-' && input[7]=='l') || (input[5]=='-' && input[6]=='l'))
    {
        l=1;
    }
    
    int n = number_of_token(input,args);

    if(n>4)
    {
        printf("\033[33m");
        printf("Too many arguments to peek\n");
        printf("\033[0m");
        return;
    }

    char buffer[PATH_MAX];


    if(n==1 || (n==2 && args[1][0]=='-' && strcmp(args[1],"-")!=0) || (n==3 && args[1][0]=='-') || strcmp(args[n-1],".")==0)
    {        
        if(getcwd(buffer,PATH_MAX+1)==NULL)
        {
            fprintf(stderr,"\033[33m");
            perror("Error opening directory");
            fprintf(stderr,"\033[0m");
            return;
        }
    }
    else if(strcmp(args[n-1],"~")==0)
    {
        strcpy(buffer,home_for_terminal);
    }
    else if(strcmp(args[n-1],"..")==0)
    {
        getcwd(buffer,PATH_MAX);
        char *lastSlash = strrchr(buffer, '/');
        if (lastSlash != NULL) 
        {
            *lastSlash = '\0';
        }
    }
    else if(strcmp(args[n-1],"-")==0)
    {
        strcpy(buffer,prev_dir_peek);
    }
    else
    {
        if(n==2)
        {
            strcpy(buffer,args[1]);
        }
        else if(n==3)
        {
            strcpy(buffer,args[2]);
        }
        else if(n==4)
        {
            strcpy(buffer,args[3]);
        }
    }
    

    print_files(buffer,a,l);
}