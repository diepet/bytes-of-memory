#include "myfunc.h"

#define ECHO_PORT 3001

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char input_line[MAXLINE], recvline[MAXLINE];
    char address[20];
    struct sockaddr_in servaddr, cliaddr;

    if(argc != 2)
	err_quit("Usage: a.out <IP Server address> <echo string>");

    sockfd = Socket(AF_INET, SOCK_STREAM, 0);
    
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

    printf("ECHO CLIENT\n");
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));

    while(fgets(input_line, MAXLINE, stdin) != NULL) {

	writen(sockfd, input_line, strlen(input_line));

	if(readline(sockfd, recvline, MAXLINE) == 0)
	    err_quit("server terminated");
		
	if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
    }

    exit(0);
}
