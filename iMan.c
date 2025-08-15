#include "headers.h"

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) 
{
    size_t real_size = size * nmemb;
    char *buffer = (char *)userp;
    strcat(buffer, (char *)contents);
    return real_size;
}

void extractName(const char* manPage, char* outputBuffer, size_t bufferSize)
{
    const char* sectionStart = strstr(manPage,"NAME\n");
    if(sectionStart!=NULL)
    {
        const char* sectionEnd = strstr(manPage,"SYNOPSIS");
        if(sectionEnd !=NULL)
        {
            size_t sectionLength = sectionEnd - sectionStart;

            if(sectionLength < bufferSize)
            {
                strncpy(outputBuffer,sectionStart,sectionLength);
                outputBuffer[sectionLength] = '\0';
            }
        }
        printf("%s\n",outputBuffer);
    }
}

void extractSynopsis(const char* manPage, char* outputBuffer, size_t bufferSize)
{
    const char* sectionStart = strstr(manPage,"SYNOPSIS\n");
    if(sectionStart!=NULL)
    {
        const char* sectionEnd = strstr(manPage,"DESCRIPTION");
        if(sectionEnd !=NULL)
        {
            size_t sectionLength = sectionEnd - sectionStart;

            if(sectionLength < bufferSize)
            {
                strncpy(outputBuffer,sectionStart,sectionLength);
                outputBuffer[sectionLength] = '\0';
            }
        }
        printf("%s\n",outputBuffer);
    }
}

void extractDescription(const char* manPage, char* outputBuffer, size_t bufferSize)
{
    const char* sectionStart = strstr(manPage,"DESCRIPTION\n");
    if(sectionStart!=NULL)
    {
        const char* sectionEnd = strstr(manPage,"AUTHOR");
        if(sectionEnd !=NULL)
        {
            size_t sectionLength = sectionEnd - sectionStart;

            if(sectionLength < bufferSize)
            {
                strncpy(outputBuffer,sectionStart,sectionLength);
                outputBuffer[sectionLength] = '\0';
            }
            else
            {
                int count = 0;
                while(count != sectionLength)
                {
                    strncat(outputBuffer,sectionStart,bufferSize);
                    count += bufferSize;
                }
            }
        }
        printf("%s\n",outputBuffer);
    }
}
char* getIPaddress()
{
    char ipstr[INET6_ADDRSTRLEN];
    char* ip = (char*)malloc(sizeof(char)*INET6_ADDRSTRLEN);
    const char *domain = "man.he.net";

    struct addrinfo hints, *result, *rp;
    int status;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_UNSPEC; // Allow both IPv4 and IPv6
    hints.ai_socktype = SOCK_STREAM; // Use a stream socket

    status = getaddrinfo(domain, NULL, &hints, &result);
    if (status != 0) 
    {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
    }

    for (rp = result; rp != NULL; rp = rp->ai_next) 
    {
        void *addr;        

        if (rp->ai_family == AF_INET) 
        { // IPv4
            struct sockaddr_in *ipv4 = (struct sockaddr_in *)rp->ai_addr;
            addr = &(ipv4->sin_addr);
            inet_ntop(rp->ai_family, addr, ipstr, sizeof(ipstr));
        } 
        // else 
        // { // IPv6
        //     struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)rp->ai_addr;
        //     addr = &(ipv6->sin6_addr);
        // }

        
    }
    strcpy(ip,ipstr);
    freeaddrinfo(result);
    return ip;
}

char* getcommand(char* input)
{
    char* com = (char*)malloc(sizeof(char)*100);
    int i = 5;
    int index = 0;
    while(input[i]!='\0')
    {
        com[index++] = input[i];
        i++;
    }
    com[index]='\0';
    return com;
}

void iMan(char* input)
{
    char* IPAddr = getIPaddress();
    const int port = 80; // HTTP typically uses port 80
    char *command = getcommand(input);

    //Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) 
    {
        printf("\033[33m");
        printf("Error in creating socket\n");
        printf("\033[0m");
        return;
    }

    // Set up the server address struct
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, IPAddr, &(server_addr.sin_addr)) <= 0) 
    {
        fprintf(stderr,"\033[33m");
        perror("inet_pton");
        fprintf(stderr,"\033[0m");
        close(sockfd);
        return;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) 
    {
        fprintf(stderr,"\033[33m");
        perror("connect");
        fprintf(stderr,"\033[0m");
        close(sockfd);
        return;
    }

    char* url_command=(char*)malloc(sizeof(char)*256);
    url_command = curl_escape(command, strlen(command));

    char response_buffer[1000000] = "";

    CURL *curl = curl_easy_init();
    if (curl) 
    {
        // Construct the URL
        char url[512];
        snprintf(url, sizeof(url), "http://%s:%d/?topic=%s&section=all", IPAddr, port, url_command);

        // Set the URL and callback function for response
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response_buffer);

        // Perform the GET request
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) 
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    } 
    else 
    {
        fprintf(stderr, "Failed to initialize libcurl.\n");
    }

    if(strstr(response_buffer,"No matches for")!=NULL)
    {
        printf("\033[33m");
        printf("ERROR\n");
        printf("                No such command\n");
        printf("\033[0m");
        return;
    }


    char nameSection[10000] = "";
    char synopsisSection[10000] = "";
    char descriptionSection[10000] = "";
    extractName(response_buffer, nameSection, sizeof(nameSection));
    extractSynopsis(response_buffer, synopsisSection, sizeof(synopsisSection));
    extractDescription(response_buffer, descriptionSection, sizeof(descriptionSection));

    close(sockfd);
    free(url_command);
}