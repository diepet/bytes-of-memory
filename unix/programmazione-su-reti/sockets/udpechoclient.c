#include "myfunc.h"

#define ECHO_PORT 3000
//#define max(x, y) ((x > y) ? x : y)

void str_cli(FILE *fp, int sockfd, struct sockaddr_in *servaddr);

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
    printf("ECHO CLIENT\n");
/*
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));
*/
    str_cli(stdin, sockfd, &servaddr);

    close(sockfd);

    exit(0);
}

void str_cli(FILE *fp, int sockfd, struct sockaddr_in *servaddr)
{
    int fd_inp = fileno(fp);
    char input_line[MAXLINE], recvline[MAXLINE];
    struct sockaddr_in temp;
    int n;
    int len;
    
    while((n = readline(fd_inp, input_line, MAXLINE)) > 0) {
	len = sizeof(temp);
	if( (sendto(sockfd, input_line, strlen(input_line), 0, (struct sockaddr *) servaddr, len) < 0))
	    err_sys("sendto error");	
	len = sizeof(temp);
	if( (n = recvfrom(sockfd, recvline, MAXLINE, 0, (struct sockaddr *) servaddr, &len)) < 0)
	    err_sys("recvfrom error");
	recvline[n] = '\0';
	fputs(recvline, stdout);
    }

/*
    fd_set fds;
    int fd_inp = fileno(fp);
    char input_line[MAXLINE], recvline[MAXLINE];
    struct sockaddr_in temp;
    int maxfd = ((fd_inp > sockfd) ? fd_inp : sockfd) + 1;
    int n, count = 0;
    int len;

    FD_ZERO(&fds);
    FD_SET(fd_inp, &fds);
    FD_SET(sockfd, &fds);
    for(;;) {
	if(select(maxfd, &fds, NULL, NULL, NULL) < 0)
	    err_sys("select error");
	if(FD_ISSET(sockfd, &fds)) {
//	    len = sizeof(struct sockaddr_in);
	    len = sizeof(temp);
	    if((n = recvfrom(sockfd, recvline, MAXLINE, 0, (struct sockaddr *) servaddr, &len)) < 0)
		err_quit("recvfrom error");
	    if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
	    fflush(stdout);
	    count -= n;
	} else FD_SET(sockfd, &fds);
	if(FD_ISSET(fd_inp, &fds)) {
	    if(readline(0, input_line, MAXLINE) > 0) {
//	    if(fgets(input_line, MAXLINE, fp) != NULL) {
//		len = sizeof(struct sockaddr_in);
		len = sizeof(temp);
		count += sendto(sockfd, input_line, strlen(input_line), 0, (struct sockaddr *) servaddr, len);
	    } else {
		while(count > 0) {
//		    len = sizeof(struct sockaddr_in);
		    len = sizeof(temp);
		    if((n = recvfrom(sockfd, recvline, MAXLINE, 0, (struct sockaddr *) servaddr, &len)) < 0)
			err_sys("recvfrom error");;
		    if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
		    count -= n;
		}
		break;
	    }
	} else FD_SET(fd_inp, &fds);
    }
*/
}








