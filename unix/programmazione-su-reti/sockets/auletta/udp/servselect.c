#include	"basic.h"
#include	"echo.h"
#include	"sig_handler.h"

int
main(int argc, char **argv)
{
	int			listenfd, connfd, udpfd;
	int			nready, maxfdp1;
	char			mesg[MAXLINE];
	pid_t			childpid;
	fd_set			rset;
	ssize_t			n;
	socklen_t		len;
	const int		on = 1;
	struct sockaddr_in	cliaddr, servaddr;
	void			sig_chld(int);

	/* Crea il socket TCP d'ascolto  */
	if( (listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = htons(SERV_PORT);

	/* setta SO_REUSEADDR per consentire di fare il bind su una porta
	   occupata */
	setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

	if( bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0 )
		err_sys("bind error");

	if( listen(listenfd, LISTENQ) < 0 )
		err_sys("listen arror");

	/* crea il socket UDP */
	if( (udpfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0 )
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = htons(SERV_PORT);

	if( bind(udpfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0 )
		err_sys("bind error");

	signal(SIGCHLD, gestisci_zombie);	

	FD_ZERO(&rset);
	maxfdp1 = MAX(listenfd, udpfd) + 1;
	for ( ; ; ) {
		FD_SET(listenfd, &rset);
		FD_SET(udpfd, &rset);
		if ( (nready = select(maxfdp1, &rset, NULL, NULL, NULL)) < 0) {
			if (errno == EINTR)
				continue;		/* ritorna al for() */
			else
				err_sys("select error");
		}

		if (FD_ISSET(listenfd, &rset)) {
			len = sizeof(cliaddr);
			if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0 )
				err_sys("accept error");
	
			if ( (childpid = fork()) == 0) {	
				close(listenfd);	
				str_echo(connfd);	
				exit(0);
			}
			close(connfd);			
		}

		if (FD_ISSET(udpfd, &rset)) {
			len = sizeof(cliaddr);
			if( (n = recvfrom(udpfd, mesg, MAXLINE, 0, (struct sockaddr *) &cliaddr, &len)) < 0 )
				err_sys("recvfrom error");

			if( sendto(udpfd, mesg, n, 0, (struct sockaddr *) &cliaddr, len) != n )
				err_sys("sendto error");
		}
	}
}
