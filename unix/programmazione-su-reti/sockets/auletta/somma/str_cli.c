#include	"basic.h"
#include	"sum.h"

void
str_cli(FILE *fp, int sockfd)
{
        int	maxfdl;
	fd_set  rset;
	char	sendline[MAXLINE], recvline[MAXLINE];
	int	n;

        FD_ZERO(&rset);
        for( ; ; ) {

            FD_SET(fileno(fp), &rset);
	    FD_SET(sockfd, &rset);
            maxfdl = MAX(fileno(fp), sockfd) + 1;
	    if( select(maxfdl, &rset, NULL, NULL, NULL) < 0 )
		err_sys("select error");

            if( FD_ISSET(sockfd, &rset) ) {
	        if ( (n = readline(sockfd, recvline, MAXLINE)) < 0) {
                     if( errno == EPIPE ) {
                         printf("str_cli: server terminated prematurely\n");
                         break;
                     }
                     else {
			 printf("errore %d\n", errno);
		         err_sys("readline error");
                     }
                } 
		if (n == 0)
		    err_quit("str_cli: server terminated prematurely");

		fputs(recvline, stdout);
            }
			
            if( FD_ISSET(fileno(fp), &rset) ) {
	        if( fgets(sendline, MAXLINE, fp) == NULL) 
                    return;
	        if( (writen(sockfd, sendline, strlen(sendline))) < 0)
		    err_sys("write error");
	    }
        }
}
