#include	"basic.h"

void
dg_cli(FILE *fp, int sockfd, const struct sockaddr *p_servaddr, socklen_t servlen)
{
	int	n;
	char	sendline[MAXLINE], recvline[MAXLINE + 1];

	if( connect(sockfd, (struct sockaddr *) p_servaddr, servlen) < 0 )
		err_sys("connect error");

	while (fgets(sendline, MAXLINE, fp) != NULL) {

		write(sockfd, sendline, strlen(sendline));

		n = read(sockfd, recvline, MAXLINE);

		recvline[n] = 0;	/* null terminate */
		fputs(recvline, stdout);
	}
}
