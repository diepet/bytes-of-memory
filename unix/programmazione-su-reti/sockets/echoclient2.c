#include "myfunc.h"

#define ECHO_PORT 3000

void str_cli(FILE *fp, int sockfd);

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char address[20];
    struct sockaddr_in servaddr, cliaddr;

    if(argc != 2)
	err_quit("Usage: client <IP Server address>");

    sockfd = Socket(AF_INET, SOCK_DGRAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(ECHO_PORT);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

/*
    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    len = sizeof(cliaddr);
    Getsockname(sockfd, (struct sockaddr *) &cliaddr, &len);

    len = sizeof(servaddr);
    Getpeername(sockfd, (struct sockaddr *) &servaddr, &len);
*/
    printf("ECHO CLIENT UDP\n");
/*
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));
*/
    str_cli(stdin, sockfd);

    close(sockfd);

    exit(0);
}

void str_cli(FILE *fp, int sockfd)
{
    fd_set fds;
    int fd_inp = fileno(fp);
    char input_line[MAXLINE], recvline[MAXLINE];
    int maxfd = max(fd_inp, sockfd) + 1;
    int n, count = 0;
    struct timeval timeout; int i = 0;

    timeout.tv_sec = 10;
    timeout.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(fd_inp, &fds);
    FD_SET(sockfd, &fds);
    for(;;) {
	if(select(maxfd, &fds, NULL, NULL, NULL) < 0)
	    err_sys("select error");
	if(FD_ISSET(sockfd, &fds)) {
	    if((n = readline(sockfd, recvline, MAXLINE)) == 0)
		err_quit("server terminated");
	    if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
	    fflush(stdout);
	    count -= n;
	} else FD_SET(sockfd, &fds);
	if(FD_ISSET(fd_inp, &fds)) {
	    if(readline(0, input_line, MAXLINE) != NULL) {
//	    if(fgets(input_line, MAXLINE, fp) != NULL) {
		count += writen(sockfd, input_line, strlen(input_line));
	    } else {
		shutdown(sockfd, SHUT_WR);
		while((n = readline(sockfd, recvline, MAXLINE)) > 0) {    
		    if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
		    count -= n;
		}
		if(n == 0 && count > 0) err_quit("server terminated 2");
		break;
	    }
	} else FD_SET(fd_inp, &fds);
    }
}








