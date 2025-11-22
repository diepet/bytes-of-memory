#include	"basic.h"
#include	"increment.h"

/* esempio di client che utilizza un server UDP concorrente */
/* il client invia un intero x ed il serve gli rimanda x+1 */

int
main(int argc, char **argv)
{
	int			x, sockfd;
	struct sockaddr_in	servaddr;

	if (argc != 3) {
		fprintf(stderr, "usage: %s <IPaddress> <x>\n", argv[0]);
		exit(-1);
	}

        x = atoi(argv[2]);

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(PORTA);
	inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

	if( (sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0 )
		err_sys("socket error");

	dg_cli(stdin, sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr), x);

	exit(0);
}
