#include	"basic.h"

#define	NDG	2000	/* #datagrams to send */
#define	DGLEN	1400	/* length of each datagram */

void
dg_loop(FILE *fp, int sockfd, const struct sockaddr *pservaddr, socklen_t servlen)
{
	int	i;
	char	sendline[MAXLINE];

	for (i = 0; i < NDG; i++) {
		sendto(sockfd, sendline, DGLEN, 0, pservaddr, servlen);
	}
}
