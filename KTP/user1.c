#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "ksocket.h"

int main(int argc, char *argv[])
{
    int sockfd;
    if((sockfd = k_socket(AF_INET, SOCK_KTP, 0)) < 0)
    {
        perror("socket");
        exit(1);
    }
    printf("Socket created\n");

    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(3000);
    dest_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(k_bind(sockfd, "127.0.0.1", 2898, "127.0.0.1", 3000) < 0)
    {
        perror("bind");
        exit(1);
    }

    printf("Bind successful\n");

    int send_count = 0, nbytes;

    char buffer[512];
    bzero(buffer, sizeof(buffer));

    FILE *fp = fopen("send.txt", "r");
    if(fp == NULL)
    {
        perror("fopen");
        exit(1);
    }
    
    while(nbytes = read(fileno(fp), buffer, sizeof(buffer)))
    {
        int send_len = k_sendto(sockfd, buffer, nbytes, 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
        send_count++;

        while(send_len < 0)
        {
            sleep(1);
            send_len = k_sendto(sockfd, buffer, nbytes, 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
            send_count++;
        }

        if(buffer[nbytes - 1] == '\n'){
            break;
        }

        bzero(buffer, sizeof(buffer));
    }
    sleep(100);

    fclose(fp);
    k_close(sockfd);    
    printf("Total k_sendto() calls sent: %d\n", send_count);
    return 0;
}