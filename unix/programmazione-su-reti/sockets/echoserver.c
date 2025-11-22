#include "myfunc.h"

#define ECHO_PORT 3001
#define LISTENQ 5

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    int i, n;
    struct sockaddr_in servaddr, cliaddr;
    int len;
    char address[20];
    char buffer[MAXLINE];

    signal(SIGCHLD, SigChildAccept);

    listenfd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(ECHO_PORT);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    Listen(listenfd, LISTENQ);

    for(;;) {
	len = sizeof(cliaddr);
	if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
	    err_sys("Accepting error");

	if(fork() == 0) {
	    close(listenfd);

	    printf("\nEcho Server: Connection by %s from its port %d accepted\n", 
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));

	    for(;;) {

		if(readline(connfd, buffer, MAXLINE) != 0) {
		    writen(connfd, buffer, strlen(buffer));
		} else
		    break;
	    }

	    close(connfd);
	    printf("Echo Server: Connection by %s from its port %d terminated\n", 
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));
	    exit(0);
	} else close(connfd);
    }
}










