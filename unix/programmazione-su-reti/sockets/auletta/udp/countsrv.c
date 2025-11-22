#include	"basic.h"
#include	"echo.h"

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
	servaddr.sin_port        = htons(SERV_PORT);

	if( bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0 )
		err_sys("bind error");

	dg_count(sockfd, (struct sockaddr *) &cliaddr, sizeof(cliaddr));

}
