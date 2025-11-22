#include	"basic.h"
#include	"echo.h"
#include	"sig_handler.h"

int
main(int argc, char **argv)
{
        pid_t			childpid;
	int			listenfd, connfd;
	struct sockaddr_in	servaddr, cliaddr;
	socklen_t		cliaddr_len;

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

	if( signal(SIGCHLD, gestisci_zombie) == SIG_ERR )
		err_sys("signal error");

	for ( ; ; ) {
		cliaddr_len = sizeof(cliaddr);
		if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &cliaddr_len)) < 0) {
		    if(errno == EINTR)
		        continue;
		    else
			err_sys("accept error");
		 }

                if( (childpid = fork()) == 0 ) {
		    close(listenfd);
		    str_echo(connfd);
		    exit(0);
		}

		close(connfd);
	}
}
