/* client.c */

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

void send_file(FILE *fp, int sockfd)
{
    char data[SIZE];
    int n;

    while ((n = fread(data, 1, SIZE, fp)) > 0)
    {
        int sent = 0;
        while (sent < n)
        {
            int bytes = write(sockfd, data + sent, n - sent);
            if (bytes < 0)
                error("ERROR writing to socket");
            sent += bytes;
        }
    }
}


int main()
{
    struct sockaddr_in serv_addr, client_addr;
    socklen_t server_len = sizeof(serv_addr);
    socklen_t client_len = sizeof(client_addr); 

    FILE *fp;
    char *filename = "Fifty.wav";

    int serverFD = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFD == -1)
    {
        error("(SOCKET)");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(serverFD, (struct sockaddr *) & serv_addr, server_len);
    if (serverFD == -1)
    {
        error("(CONNECT)");
    }

    fp = fopen(filename, "r");
    if(fp == NULL)
    {
        perror("[-]FOPEN : Failed to reading the file");
    }

    printf("[+]File has been open and read\n");

    send_file(fp, serverFD);
    printf("[+]File sending succesfuly\n");

    close(serverFD);
}

void error(const char *message)
{
    perror(message);
    exit(1);
}