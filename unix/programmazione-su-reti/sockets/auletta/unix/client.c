#include	"basic.h"
#include	"echo.h"

int
main(int argc, char **argv)
{
	int			sockfd, n;
	struct sockaddr_un	servaddr;

	if ( (sockfd = socket(AF_LOCAL, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sun_family = AF_LOCAL;
	strcpy(servaddr.sun_path, UNIXSTR_PATH);

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
		err_sys("connect error");

        str_cli(stdin, sockfd);	

	exit(0);
}
