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
    if(k_bind(sockfd, "127.0.0.1", 9000, "127.0.0.1", 9898) < 0)
    {
        perror("bind");
        exit(1);
    }
    printf("Bind successful\n");
    struct sockaddr_in src_addr;
    src_addr.sin_family = AF_INET;
    src_addr.sin_port = htons(9898);
    src_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int len = sizeof(src_addr);

    FILE *fp = fopen("recv1.txt", "w");

    char buffer[512];
    bzero(buffer, sizeof(buffer));

    int recv_count = 0, nbytes;

    while(1){
        nbytes = k_recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&src_addr, &len);
        recv_count++;

        if(nbytes > 0){
            write(fileno(fp), buffer, nbytes);
            if(buffer[nbytes - 1] == '\n'){
                break;
            }
        }
        else{
            sleep(1);
        }
        bzero(buffer, sizeof(buffer));
    }
    sleep(100);
    fclose(fp);
    k_close(sockfd);
    printf("Total k_recvfrom() calls made: %d\n", recv_count);
    return 0;
}