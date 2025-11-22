#include "myfunc.h"

#define TIME_PORT 2000
#define LISTENQ 5

void SigUsr1(int signo)
{
    printf("Agg acchiappt o signal\n");
}

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    int n;
    struct sockaddr_in servaddr, cliaddr;
    int len;
    char client_address[20];
    char buffer[MAXLINE];
    time_t ticks;

    signal(SIGCHLD, SigChildAccept);
    signal(SIGUSR1, SigUsr1);

    listenfd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(TIME_PORT);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    Listen(listenfd, LISTENQ);

    for(;;) {
	len = sizeof(cliaddr);
	if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
	    err_sys("errore accettazione richiesta");

	if(fork() == 0) {
	    close(listenfd);
	    printf("Time Server: Connection by %s from its port %d accepted\n", inet_ntop(AF_INET, &cliaddr.sin_addr, client_address, 20), ntohs(cliaddr.sin_port));

	    ticks = time(NULL);
	    snprintf(buffer, sizeof(buffer), "%.24s\r\n", ctime(&ticks));


	    if( (n = write(connfd, buffer, strlen(buffer))) < 0)
		err_sys("errore write:");

	    printf("Server: Ho scritto %d caratteri sul socket\n", n);

	    close(connfd);
	    exit(0);
	} else close(connfd);
    }
}
