#include	"basic.h"
#include	"daytimetcp.h"

int
main(int argc, char **argv)
{
	int			sockfd, n;
	char			buff[MAXLINE], recvline[MAXLINE + 1];
	struct sockaddr_in	servaddr, localaddr, peeraddr;
        socklen_t		localaddr_len, peeraddr_len;

	if (argc != 2)
		err_quit("usage: a.out <IPaddress>");

	if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port   = htons(PORT);	
	if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
		err_quit("inet_pton error for %s", argv[1]);

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
		err_sys("connect error");

        localaddr_len = sizeof(localaddr);
        getsockname(sockfd, (struct sockaddr*) &localaddr, &localaddr_len);
        /* ottiene l'indirizzo IP ed il numero di porta assegnato dal
           sistema operativo alla connessione identificata da sockfd */
	printf("Indirizzo locale %s, porta %d\n",
	      inet_ntop(AF_INET, &localaddr.sin_addr, buff, sizeof(buff)),
              ntohs(localaddr.sin_port));

        peeraddr_len = sizeof(peeraddr);
        getpeername(sockfd, (struct sockaddr*) &peeraddr, &peeraddr_len);
        /* ottiene l'indirizzo IP ed il numero di porta assegnato dal
           sistema operativo alla connessione identificata da sockfd 
           (se il server è ricorsivo sarà diverso dalla well-known port) */
	printf("Connessione con %s, porta %d\n",
	      inet_ntop(AF_INET, &peeraddr.sin_addr, buff, sizeof(buff)),
              ntohs(peeraddr.sin_port));

	while ( (n = read(sockfd, recvline, MAXLINE)) > 0) {
		recvline[n] = 0;	/* null terminate */
		if (fputs(recvline, stdout) == EOF)
			err_sys("fputs error");
	}
	if (n < 0)
		err_sys("read error");

	exit(0);
}
