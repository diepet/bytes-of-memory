#include "myfunc.h"
#include "goal.h"

int main(int argc, char *argv[])
{
    fd_set fds;
    int len;
    int sockfd;
    char address[20];
    char teamname[MAXLINE];
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;
    int n;

    printf("GOAL!\n");

    if(argc != 2)
	err_quit("Usage: %s <IP Goal Server address>", argv[0]);

    sockfd = Socket(AF_INET, SOCK_DGRAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(GOAL_USER_PORT);

    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (SA *) &servaddr, sizeof(servaddr));

    do {
	printf("Inserisci squadra:");
	fgets(teamname, MAXLINE, stdin);
    } while(strcmp(teamname, WRONG_TEAM) == 0);

    do { 
	sprintf(buffer, "0\n%s", teamname);

	Send(sockfd, buffer, strlen(buffer), 0);
	
	n = Recv(sockfd, buffer, MAXLINE, 0);
	buffer[n] = '\0';
        printf("ho ricevuto:%s\n", buffer);
	sleep(2);
    } while(strcmp(buffer, RETRY_LATER) == 0);

    FD_ZERO(&fds);
    FD_SET(fileno(stdin), &fds);
    FD_SET(sockfd, &fds);

    for(;;) {
	printf("Inserisci comando:");
	if(select(sockfd + 1, &fds, NULL, NULL, NULL) == -1)
	    err_sys("select error");
	if(FD_ISSET(fileno(stdin), &fds)) {
	    fgets(buffer, MAXLINE, stdin);
	    Send(sockfd, buffer, strlen(buffer), 0);
	} else FD_SET(fileno(stdin), &fds);
	if(FD_ISSET(sockfd, &fds)) {
	    n = Recv(sockfd, buffer, MAXLINE, 0);
	    buffer[n] = '\0';
	    printf("\nho ricevuto:%s", buffer);	    
	} else FD_SET(sockfd, &fds);
    }
}
