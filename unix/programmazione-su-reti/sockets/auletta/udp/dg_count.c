#include	"basic.h"

static void	recvfrom_int(int);
static int	count;

void
dg_count(int sockfd, struct sockaddr *pcliaddr, socklen_t clilen)
{
	int		n;
	socklen_t	len;
	char		mesg[MAXLINE];

	signal(SIGINT, recvfrom_int);

	n = 240 * 1024;
	setsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, &n, sizeof(n));

	for ( ; ; ) {
		len = clilen;
		recvfrom(sockfd, mesg, MAXLINE, 0, pcliaddr, &len);

		count++;
	}
}

static void
recvfrom_int(int signo)
{
	printf("\ndatagrams ricevuti: %d\n", count);
	exit(0);
}
