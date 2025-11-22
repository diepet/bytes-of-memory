#include	"basic.h"
#include	"echo.h"

int
main(int argc, char **argv)
{
	int			sockfd;
	struct sockaddr_in	servaddr;

	if (argc != 2)
		err_quit("usage: countclient <IPaddress>");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(SERV_PORT);
	inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

	if( (sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0 )
		err_sys("socket error");

	/* chiama la funzione dg_loop che svolge tutto il lavoro del client. 
           Alla funzione dobbiamo passare anche l'indirizzo del server a cui 
           spedire ogni datagram. */

	dg_loop(stdin, sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

	exit(0);
}
