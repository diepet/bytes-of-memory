#include "myfunc.h"

#define ECHO_PORT 3000
#define LISTENQ 5

int main(int argc, char *argv[])
{
    struct sockaddr_in servaddr, cliaddr;
    int sockfd;
    int n;
    int len;
    char address[20];
    char buffer[MAXLINE];

    sockfd = Socket(AF_INET, SOCK_DGRAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(ECHO_PORT);

    Bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    for(;;) {
	len = sizeof(cliaddr);
	if( (n = recvfrom(sockfd, buffer, MAXLINE, 0, (struct sockaddr *) &cliaddr, &len)) < 0)
	    err_sys("recvfrom error");
	buffer[n] = '\0';
	printf("UDP SERVER: Ho ricevuto %s", buffer);
	if( (sendto(sockfd, buffer, n, 0, (struct sockaddr *) &cliaddr, len) < 0))
	    err_sys("sendto error");
    }
}
