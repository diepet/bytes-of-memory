#include	"basic.h"
#include	"echo.h"

/* client utilizzante una connect non bloccante */

int
main(int argc, char **argv)
{
	int			sockfd;
	struct sockaddr_in	servaddr;

	if (argc != 2)
		err_quit("usage: client <IPaddress>");

	if( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(PORTA);
	inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

	if( connect_nobl(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)))
		err_sys("connect error");

	str_cli(stdin, sockfd);		

	exit(0);
}
