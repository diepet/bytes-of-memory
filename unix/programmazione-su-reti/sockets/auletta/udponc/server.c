#include	"basic.h"
#include	"increment.h"

int
main(int argc, char **argv)
{
	int			sockfd;
	struct sockaddr_in	servaddr, cliaddr;

	if( (sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0 )
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = htons(PORTA);

	bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)); 

	dg_incr(sockfd, (struct sockaddr *) &cliaddr, sizeof(cliaddr));

}
