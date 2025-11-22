#include "myfunc.h"

#define TIME_PORT 2000
#define LISTENQ 5

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    int n;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];
    time_t ticks;

    listenfd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(TIME_PORT);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    Listen(listenfd, LISTENQ);

    for(;;) {
	if( (connfd = accept(listenfd, (struct sockaddr *) NULL, NULL)) < 0)
	    err_sys("Accepting error");
	
	ticks = time(NULL);
	snprintf(buffer, sizeof(buffer), "%.24s\r\n", ctime(&ticks));

	if( (n = write(connfd, buffer, strlen(buffer)) < 0))
	    err_sys("write error");

	printf("Server: Ho scritto %d caratteri sul socket\n", n);

	close(connfd);
    }
}
