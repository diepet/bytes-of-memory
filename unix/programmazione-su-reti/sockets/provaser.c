#include "myfunc.h"

#define ECHO_PORT 3000
#define LISTENQ 5

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;

    int len;
    char address[20];
//    char buffer[MAXLINE];
    char buffer[75536];
    fd_set connected;
    int maxfd;
    int selected;
    int n;

    signal(SIGCHLD, SigChildAccept);

    listenfd = Socket(AF_INET, SOCK_DGRAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(ECHO_PORT);

    len = sizeof(int);
    getsockopt(listenfd, SOL_SOCKET, SO_RCVBUF, &n, &len);
    printf("Lunghezza buffer %d\n", n);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    n = 80000;
    setsockopt(listenfd, SOL_SOCKET, SO_RCVBUF, &n, len);
    len = sizeof(int);
    getsockopt(listenfd, SOL_SOCKET, SO_RCVBUF, &n, &len);
    printf("Lunghezza buffer %d\n", n);

/*
    Listen(listenfd, LISTENQ);

    if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
	err_sys("Accepting error");

    printf("\nEcho Server: Connection by %s from its port %d accepted\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port));
*/
    FD_ZERO(&connected);
    FD_SET(listenfd, &connected);

    select(listenfd + 1, &connected, NULL, NULL, NULL);
    n = Recvfrom(listenfd, buffer, 65535, 0, NULL, NULL);
//    buffer[n] = '\0';
    
    printf("ho letto %s\n", buffer);
    printf("letti:%d\n", n);
/*
    select(listenfd + 1, &connected, NULL, NULL, NULL);
    n = Recvfrom(listenfd, buffer, 10, 0, NULL, NULL);
    buffer[n] = '\0';
    printf("ho letto %s\n", buffer);
*/
}
