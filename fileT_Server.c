/* server.c */

/* Standart librairies */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* System librairies */
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SIZE 32768

void error(const char *message);

void write_file(int newsocketFD)
{
    FILE *fp = fopen("RCV", "wb");
    if(fp == NULL)
    {
        perror("[-]Failed to create file");
        return;
    }

    char buffer[SIZE];
    int n;

    while((n = read(newsocketFD, buffer, SIZE)) > 0)
    {
        fwrite(buffer, 1, n, fp);
    }

    if(n < 0)
        perror("[-]Error reading from socket");

    fclose(fp);
    printf("[+] File received successfully.\n");
}



void send_file(FILE *fp, int socketFD)
{
    char data[SIZE] = { 0 };
    while(fgets(data, SIZE, fp) != NULL)
    {
        if(send(socketFD, data, sizeof(data), 0) == -1)
        {
            perror("[-]Failed to send file");
            exit(1);
        }
        
        bzero(data, SIZE);
    }
}

int main()
{
    struct sockaddr_in serv_addr, client_addr;
    socklen_t server_len = sizeof(serv_addr);
    socklen_t client_len = sizeof(client_addr); 

    int serverFD = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFD == -1)
    {
        error("(SOCKET)");
    }

    int opt = 1;
    setsockopt(serverFD, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverFD, (struct sockaddr *) & serv_addr, server_len);
    
    listen(serverFD, 1);
    printf("Waiting for a new connection...\n");

    int clientFD = accept(serverFD, (struct sockaddr *) & client_addr, &client_len);
    if(clientFD == -1)
    {
        error("(ACCEPT)");
    }

    printf("Client is connected !\n");

    write_file(clientFD);
    printf("Data written on the FileR\n");
    
    close(serverFD);
    close(clientFD);
}

void error(const char *message)
{
    perror(message);
    exit(1);
}
