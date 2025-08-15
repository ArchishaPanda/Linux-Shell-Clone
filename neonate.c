#include "headers.h"

int timer;

void die(const char *s) 
{
    perror(s);
    exit(1);
}
struct termios orig_termios;

void disableRawMode() 
{
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
        die("tcsetattr");
}

void enableRawMode() 
{
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) die("tcgetattr");
    atexit(disableRawMode);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr");
}

void printpid()
{    
    FILE *file = fopen("/proc/sys/kernel/ns_last_pid", "r");
    if (file) 
    {
        int last_pid;
        fscanf(file, "%d", &last_pid);
        printf("Process-ID: %d\r\n", last_pid);
        fclose(file);
    } 
    alarm(timer);
}

int extractTime(char *input) 
{
    const char *searchStr = "-n ";       
  
    const char *numberStart = strstr(input, searchStr);

    if (numberStart != NULL) 
    {
        numberStart += strlen(searchStr);
        int number = atoi(numberStart);
        return number;
    }
    else
    {
        return -1;
    }
}

void neonate(char* input)
{
    timer = extractTime(input);
    if(timer==-1)
    {
        printf("\033[33m");
        printf("Error: Neonate syntax not followed\n");
        printf("\033[0m");
        return;
    }       
    
    enableRawMode();   
    while (1) 
    { 
        alarm(timer);
        signal(SIGALRM, printpid);       

        char c = getchar();
        if(c=='x')
        {
            alarm(0);
            break;
        }        
    } 
    disableRawMode();           
}    
