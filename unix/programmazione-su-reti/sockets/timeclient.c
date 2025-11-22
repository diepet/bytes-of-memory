#include "myfunc.h"

#define TIME_PORT 2000

void SigUsr1(int signo)
{
    printf("agg magnat o signale\n");
}

int main(int argc, char *argv[])
{
    int sockfd, n;
    char recvline[MAXLINE + 1];
    struct sockaddr_in servaddr;

    signal(SIGUSR1, SigUsr1);

    if(argc != 2)
	err_quit("Usage: a.out <IP Server address>");

    sockfd = Socket(AF_INET, SOCK_STREAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(TIME_PORT);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    while( (n = read(sockfd, recvline, MAXLINE)) > 0) 
	recvline[n] = '\0';

    if(fputs(recvline, stdout) == EOF)  err_quit("fputs error");

    if(n < 0) {
	printf("errno:%d\n", errno);
	err_sys("read error");
    }

    exit(0);
}








