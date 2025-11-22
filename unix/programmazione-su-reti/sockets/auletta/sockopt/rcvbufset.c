#include	"basic.h"
#include	<netinet/tcp.h>		/* for TCP_MAXSEG */

int
main(int argc, char **argv)
{
	int			sockfd, rcvbuf, mss;
	socklen_t		len;
	struct sockaddr_in	servaddr;

	if (argc != 2)
		err_quit("usage: rcvbufset <IPaddress>");

	if( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
		err_sys("socket error");

	len = sizeof(rcvbuf);
        /* legge la dimensione del buffer di ricezione */
	if( getsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, &rcvbuf, &len) == -1 )
		err_ret("getsockopt error");
	len = sizeof(mss);
        /* legge la dimensione del MSS */
	if( getsockopt(sockfd, IPPROTO_TCP, TCP_MAXSEG, &mss, &len) == -1 )
		err_ret("getsockopt error");
	printf("defaults: SO_RCVBUF = %d, MSS = %d\n", rcvbuf, mss);

	rcvbuf = 9973;		
        /* modifica la dimensione del buffer di ricezione */
	if( setsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, &rcvbuf, sizeof(rcvbuf)) == -1 )
		err_ret("setsockopt error");
	len = sizeof(rcvbuf);
        /* legge la dimensione del buffer di ricezione dopo la modifica */
	if( getsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, &rcvbuf, &len)  == -1 )
                err_ret("getsockopt error");
	printf("SO_RCVBUF = %d (after setting it to 9973)\n", rcvbuf);

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(55550);		/* daytime server */
	inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
                err_sys("connect error");

	len = sizeof(rcvbuf);
        /* legge la dimensione del buffer di ricezione dopo aver effettuato 
           la connessione */
	if( getsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, &rcvbuf, &len) == -1 )
		 err_ret("getsockopt error");
	len = sizeof(mss);
        /* legge la dimensione del MSS concordata tra i due endpoint */
	if( getsockopt(sockfd, IPPROTO_TCP, TCP_MAXSEG, &mss, &len) == -1 )
		 err_ret("getsockopt error");
	printf("after connect: SO_RCVBUF = %d, MSS = %d\n", rcvbuf, mss);


	 exit(0);
}
