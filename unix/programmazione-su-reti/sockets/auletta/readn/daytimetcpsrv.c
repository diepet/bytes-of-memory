#include	"basic.h"
#include	"daytimetcp.h"
#include	<time.h>

int
main(int argc, char **argv)
{
        pid_t			pid;
	int			listenfd, connfd;
	int			i;
	struct sockaddr_in	servaddr, cliaddr;
	socklen_t		len;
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

	for ( ; ; ) {
		len = sizeof(cliaddr);
		if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
			err_sys("accept error");

                printf( "connection from %s, port %d\n", inet_ntop(AF_INET, &cliaddr.sin_addr, buff, sizeof(buff)), ntohs(cliaddr.sin_port) );

                if( (pid = fork()) == 0 ) {
		    close(listenfd);
        	    ticks = time(NULL);
        	    snprintf(buff, sizeof(buff), "%.24s\r\n", ctime(&ticks));
        	    for(i = 0; i < 10000; i++) {
			if(!(i%10))
			   printf("%d\n", i);
		        if(writen(connfd, buff, strlen(buff)) != strlen(buff) )
		           err_sys("write error");
                    }
		    close(connfd);
		    exit(0);
		}

		close(connfd);
	}
}
