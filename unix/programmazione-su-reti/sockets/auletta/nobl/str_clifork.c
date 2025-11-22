#include	"basic.h"
#include	"echo.h"

/* utilizza la fork invece dei socket non bloccanti per
   svincolare le oprazioni sul socket dalle operazioni 
   su stdin e stdout */

void
str_cli(FILE *fp, int sockfd)
{
	pid_t	pid;
	char	sendline[MAXLINE], recvline[MAXLINE];

/* il processo padre si occupa di comunicazione stdin -> server */
/* il processo figlio si occupa di comunicazione server -> stdout */
	if( (pid = fork()) == 0) {	
	/* figlio */
	    while (readline(sockfd, recvline, MAXLINE) > 0)
		  fputs(recvline, stdout);

	    kill(getppid(), SIGTERM);	/* in case parent still running */
            exit(0);
	}

	/* padre */
	while (fgets(sendline, MAXLINE, fp) != NULL)
		writen(sockfd, sendline, strlen(sendline));

	shutdown(sockfd, SHUT_WR);	/* EOF on stdin, manda FIN */
	pause();
	return;
}
