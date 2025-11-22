#include	"basic.h"

void
dg_cli(FILE *fp, int sockfd, const struct sockaddr * pservaddr, socklen_t servlen)
{
	int			n;
	char			sendline[MAXLINE], recvline[MAXLINE + 1];
	struct timeval		tv;
	socklen_t		len;

	getsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, &len);
	fprintf(stderr,"default di SO_RCVTIMEO = %d.%d\n", tv.tv_sec, tv.tv_usec);
	tv.tv_sec = 5;
	tv.tv_usec = 0;
	setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	getsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, &len);
	fprintf(stderr,"nuovo valore di SO_RCVTIMEO = %d.%d\n", tv.tv_sec, tv.tv_usec);

	while (fgets(sendline, MAXLINE, fp) != NULL) {

		sendto(sockfd, sendline, strlen(sendline), 0, pservaddr, servlen);

		n = recvfrom(sockfd, recvline, MAXLINE, 0, NULL, NULL);
		if (n < 0) {
			if (errno == EWOULDBLOCK) {
				fprintf(stderr, "socket timeout\n");
				continue;
			} else
				err_sys("recvfrom error");
		}

		recvline[n] = 0;	
		fputs(recvline, stdout);
	}
}
