#include	"basic.h"
#include	<time.h>

int
main(int argc, char **argv)
{
        pid_t			pid;
	int			listenfd, connfd;
	struct sockaddr_in	servaddr;
	char			buff[MAXLINE];
	time_t			ticks;
        struct servent		*sp;

	if( (listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

        if( (sp = getservbyname("daytime", "tcp")) == NULL ) {
		fprintf(stderr, "getservbyame error for %s", argv[2]);
		exit(-1);
        }

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = sp->s_port;

	if( (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr))) < 0)
		err_sys("bind error");

	if( listen(listenfd, 5) < 0 )
		err_sys("listen error");

	for ( ; ; ) {
		if( (connfd = accept(listenfd, (struct sockaddr *) NULL, NULL)) < 0)
			err_sys("accept error");

                if( (pid = fork()) == 0 ) {
		    close(listenfd);
        	    ticks = time(NULL);
        	    snprintf(buff, sizeof(buff), "%.24s\r\n", ctime(&ticks));
        	    write(connfd, buff, strlen(buff));
		    close(connfd);
		    exit(0);
		}

		close(connfd);
	}
}
