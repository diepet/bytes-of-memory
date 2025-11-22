#include	"basic.h"
#include	<netinet/tcp.h>		/* for TCP_MAXSEG value */

int
main(int argc, char **argv)
{
	int		sockfd, mss, sendbuff;
	socklen_t	optlen;

	if( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
		err_sys("socket error");

	optlen = sizeof(mss);
	/* Legge e stampa il valore del MSS fissato da TCP */
	if( getsockopt(sockfd, IPPROTO_TCP, TCP_MAXSEG, &mss, &optlen) == -1 )
		err_ret("getsockopt error");
	printf("TCP mss = %d\n", mss);

	/* Modifica la dimensione del buffer di invio */ 
	sendbuff = 65536;
	if( setsockopt(sockfd, SOL_SOCKET, SO_SNDBUF, &sendbuff, sizeof(sendbuff)) == -1 )
		err_ret("setsockopt error");

	optlen = sizeof(sendbuff);
	/* Legge e stampa il nuovo valore della dimensione del buffer */
	if( getsockopt(sockfd, SOL_SOCKET, SO_SNDBUF, &sendbuff, &optlen) == -1 )
		 err_ret("getsockopt error");
	printf("send buffer size = %d\n", sendbuff);
	exit(0);
}
