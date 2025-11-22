#include	"basic.h"
#include	"echo.h"
#include	"sig_handler.h"

int
main(int argc, char **argv)
{
        pid_t			childpid;
	int			listenfd, connfd;
	struct sockaddr_un	servaddr, cliaddr;
	socklen_t		cliaddr_len;

	if( (listenfd = socket(AF_LOCAL, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	unlink(UNIXSTR_PATH);
	bzero(&servaddr, sizeof(servaddr));
	servaddr.sun_family      = AF_LOCAL;
	strcpy(servaddr.sun_path, UNIXSTR_PATH);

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
