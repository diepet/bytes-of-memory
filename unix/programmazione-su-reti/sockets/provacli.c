#include "myfunc.h"

#define ECHO_PORT 3000

void str_cli(FILE *fp, int sockfd);

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char address[20];
    struct sockaddr_in servaddr, cliaddr;

    if(argc != 2)
	err_quit("Usage: client <IP Server address>");

    sockfd = Socket(AF_INET, SOCK_DGRAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(ECHO_PORT);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    len = sizeof(cliaddr);
    Getsockname(sockfd, (struct sockaddr *) &cliaddr, &len);
    len = sizeof(servaddr);
    Getpeername(sockfd, (struct sockaddr *) &servaddr, &len);
    printf("CLIENT\n");
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));

    str_cli(stdin, sockfd);

    close(sockfd);

    exit(0);
}

void str_cli(FILE *fp, int sockfd)
{
    char buffer[65536];
    int i;

    for(i=0; i<65534; i++) buffer[i] = 'a' + (i % 24);
    buffer[65534] = '\0';

    writen(sockfd, buffer, 65507);
}
