#include "myfunc.h"
#include "shared_var.h"

#define max(x, y) (x > y) ? x : y

#define LISTENQ 5

int main(void)
{
    int read_fd, inc_fd, dec_fd, maxfd;
    int currfd;
    struct sockaddr_in servaddr, cliaddr;
    fd_set set;
    int len;
    char sendline[MAXLINE];
    char address[20];
    int var = 0;

    read_fd = Socket(AF_INET, SOCK_STREAM, 0);
    inc_fd = Socket(AF_INET, SOCK_STREAM, 0);
    dec_fd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(READ_PORT);
    Bind(read_fd, (struct sockaddr *) &servaddr, sizeof(servaddr));
    Listen(read_fd, LISTENQ);

    servaddr.sin_port = htons(INCR_PORT);
    Bind(inc_fd, (struct sockaddr *) &servaddr, sizeof(servaddr));
    Listen(inc_fd, LISTENQ);

    servaddr.sin_port = htons(DECR_PORT);
    Bind(dec_fd, (struct sockaddr *) &servaddr, sizeof(servaddr));
    Listen(dec_fd, LISTENQ);

    FD_ZERO(&set);
    FD_SET(read_fd, &set);
    FD_SET(inc_fd, &set);
    FD_SET(dec_fd, &set);

    maxfd = max(read_fd, inc_fd);
    maxfd = max(maxfd, dec_fd);
    maxfd++;

    while(1) {
	if(select(maxfd, &set, NULL, NULL, NULL) == -1)
	    err_sys("select error");
	if(FD_ISSET(read_fd, &set)) {
	    len = sizeof(cliaddr);
	    if((currfd = accept(read_fd, (struct sockaddr *) &cliaddr, &len)) == -1)
		err_sys("accept error");

	    printf("Shared Variable Server port %d: Connection from  %s port %d accepted\n", 
		   READ_PORT,
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));

	    sprintf(sendline, "%d\n", var);
	    if(writen(currfd, sendline, strlen(sendline)) < 0)
		err_sys("writen error");

	    close(currfd);
	} else FD_SET(read_fd, &set);
	if(FD_ISSET(inc_fd, &set)) {
	    len = sizeof(cliaddr);
	    if((currfd = accept(inc_fd, (struct sockaddr *) &cliaddr, &len)) == -1)
		err_sys("accept error");

	    printf("Shared Variable Server port %d: Connection from  %s port %d accepted\n", 
		   INCR_PORT,
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));

	    sprintf(sendline, "%d\n", ++var);
	    if(writen(currfd, sendline, strlen(sendline)) < 0)
		err_sys("writen error");

	    close(currfd);
	} else FD_SET(inc_fd, &set);
	if(FD_ISSET(dec_fd, &set)) {
	    len = sizeof(cliaddr);
	    if((currfd = accept(dec_fd, (struct sockaddr *) &cliaddr, &len)) == -1)
		err_sys("accept error");

	    printf("Shared Variable Server port %d: Connection from  %s port %d accepted\n", 
		   DECR_PORT,
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));

	    sprintf(sendline, "%d\n", --var);
	    if(writen(currfd, sendline, strlen(sendline)) < 0)
		err_sys("writen error");

	    close(currfd);
	} else FD_SET(dec_fd, &set);
    }
}
