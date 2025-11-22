#include	"basic.h"
#include	"sum.h"

void
str_sum(int sockfd)
{
        int		i, arg1, arg2;
	ssize_t		n;
	char		sendline[MAXLINE], rcvline[MAXLINE];
        char c;

	for ( ; ; ) {
		if ( (n = readline(sockfd, rcvline, MAXLINE)) == 0)
			return;		/* connection closed by other end */
                /* legge dalla stringa passata dal client i due interi 
                   da sommare */
                if( sscanf(rcvline, "%d %d", &arg1, &arg2) == 2 ) 
			/* converte il risultato in stringa e lo scrive nel 
                           buffer */
			sprintf(sendline, "%d\n", arg1 + arg2);
		else 
			sprintf(sendline, "input error\n");
		n = strlen(sendline);
		writen(sockfd, sendline, n);
	}
}
