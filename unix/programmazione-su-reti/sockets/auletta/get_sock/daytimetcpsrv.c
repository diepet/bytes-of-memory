#include	"basic.h"
#include	"daytimetcp.h"
#include	<time.h>

int
main(int argc, char **argv)
{
        pid_t			pid;
	int			listenfd, connfd;
	struct sockaddr_in	servaddr, cliaddr;
	socklen_t		cliaddr_len, servaddr_len, ;
	char			buff[MAXLINE];
	time_t			ticks;

	if( (listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = htons(PORT);	/* daytime server */

	if( (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr))) < 0)
		err_sys("bind error");

	if( listen(listenfd, LISTENQ) < 0 )
		err_sys("listen error");

	getsockname(listenfd, (struct sockaddr*) &servaddr, &servaddr_len);
               /* ottiene l'indirizzo IP ed il numero di porta assegnati al server */
	       inet_ntop(AF_INET, &servaddr.sin_addr, buff, sizeof(buff));
               printf("listenfd: \tIndirizzo locale %s, porta %d\n", buff, 
                     ntohs(servaddr.sin_port));

	for ( ; ; ) {
		cliaddr_len = sizeof(cliaddr);
		if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &cliaddr_len)) < 0)
			err_sys("accept error");

                printf( "\t\tConnessione da %s, porta %d\n", 
                      inet_ntop(AF_INET, &cliaddr.sin_addr, buff, sizeof(buff)),
		       ntohs(cliaddr.sin_port) );

                if( (pid = fork()) == 0 ) {
                    struct sockaddr_in child_servaddr;
                    int child_servaddr_len;

		    close(listenfd);
  
                    child_servaddr_len = sizeof(child_servaddr);
		    getsockname(connfd, (struct sockaddr*) &child_servaddr, &child_servaddr_len);
                    /* ottiene l'indirizzo IP ed il numero di porta assegnati al figlio del server */
		    inet_ntop(AF_INET, &child_servaddr.sin_addr, buff, sizeof(buff));
                    printf("connfd: \tIndirizzo locale\t %s, porta %d\n", buff, 
                          ntohs(child_servaddr.sin_port));

        	    ticks = time(NULL);
        	    snprintf(buff, sizeof(buff), "%.24s\r\n", ctime(&ticks));
        	    write(connfd, buff, strlen(buff));
		    close(connfd);
		    exit(0);
		}

		close(connfd);
	}
}
