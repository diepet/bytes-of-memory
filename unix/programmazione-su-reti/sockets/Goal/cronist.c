#include "myfunc.h"
#include "goal.h"

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char address[20];
    char team1[MAXLINE], team2[MAXLINE];
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;
    int n;
    int match_id;
    int command;
    int goal1, goal2;

    if(argc != 2)
	err_quit("Usage: %s <IP Goal Server address>", argv[0]);

    sockfd = Socket(AF_INET, SOCK_DGRAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(GOAL_CRONIST_PORT);

    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (SA *) &servaddr, sizeof(servaddr));

    printf("Inserisci squadra 1 della partita:");
    fgets(team1, MAXLINE, stdin);
    printf("Inserisci squadra 2 della partita:");
    fgets(team2, MAXLINE, stdin);

    sprintf(buffer, "0\n%s%s0\n0\n", team1, team2);
    Send(sockfd, buffer, strlen(buffer), 0);

    n = Recv(sockfd, buffer, MAXLINE, 0);
    buffer[n] = '\0';
    printf("ho ricevuto:%s", buffer);

    match_id = atoi(buffer);
    
    for(;;) {
	printf("Inserisci comando:");
	command = atoi(fgets(buffer, MAXLINE, stdin));
	printf("Inserisci gol1:");
	goal1 = atoi(fgets(buffer, MAXLINE, stdin));
	printf("Inserisci gol2:");
	goal2 = atoi(fgets(buffer, MAXLINE, stdin));
	sprintf(buffer, "%d\n%d\n%d\n%d\n%d\n", command, 
		match_id, match_id,
		goal1, goal2);
	Send(sockfd, buffer, strlen(buffer), 0);
    }
}









