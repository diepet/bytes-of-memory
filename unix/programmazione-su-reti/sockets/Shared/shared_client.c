#include "myfunc.h"
#include "shared_var.h"

void str_cli(int sockfd);

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    int port;
    int op;
    char address[20];
    struct sockaddr_in servaddr, cliaddr;

    if(argc != 3) { 
	printf("Usage: client <IP Server address> <number operation>\n");
	err_quit("<number operion> --> 0 = read, 1 = increment, 2 = decrement");
    }

    sockfd = Socket(AF_INET, SOCK_STREAM, 0);
    

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    switch(op = atoi(argv[2])) {
	case 0 : port = READ_PORT;
	         break;
	case 1 : port = INCR_PORT;
	         break;
	case 2 : port = DECR_PORT;
	         break;
	default : err_quit("operation %d not defined", atoi(argv[2]));
    }
    servaddr.sin_port = htons(port);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    len = sizeof(cliaddr);
    Getsockname(sockfd, (struct sockaddr *) &cliaddr, &len);

    len = sizeof(servaddr);
    Getpeername(sockfd, (struct sockaddr *) &servaddr, &len);

    printf("SHARED VARIABLE\n");
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));

    str_cli(sockfd);

    close(sockfd);

    exit(0);
}

void str_cli(int sockfd)
{
    char recvline[MAXLINE];

    if(readline(sockfd, recvline, MAXLINE) > 0)
	printf("Value: %d\n", atoi(recvline));
    else
	err_sys("server terminated");
}
