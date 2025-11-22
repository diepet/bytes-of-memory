#include	"basic.h"
#include	"echo.h"

int
main(int argc, char **argv)
{
	int			sockfd, n;
	struct sockaddr_in	servaddr;

	if (argc != 2)
		err_quit("usage: echotcpcli <IPaddress>");

	if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port   = htons(PORT2);	/* echo server con select */
	if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
		err_quit("inet_pton error for %s", argv[1]);

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
		err_sys("connect error");

        str_cli(stdin, sockfd);	/* svolge tutto il lavoro del client */

	exit(0);
}
