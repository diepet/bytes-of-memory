#include "myfunc.h"
#include "zodiac.h"

#define QUIT_STRING "quit"
#define max(x, y) ((x > y) ? x : y)

void str_cli(FILE *fp, int sockfd);
int ReadFromSocketAndPrint(int sockfd);
int PromptRichiesta(FILE *fp, int sockfd);
void LeggiRimanentiOroscopi(int sockfd, int count);

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char address[20];
    struct sockaddr_in servaddr, cliaddr;

    if(argc != 2)
	err_quit("Usage: oroscopo <IP Server address>");

    sockfd = Socket(AF_INET, SOCK_STREAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(ZODIAC_PORT);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    len = sizeof(cliaddr);
    Getsockname(sockfd, (struct sockaddr *) &cliaddr, &len);

    len = sizeof(servaddr);
    Getpeername(sockfd, (struct sockaddr *) &servaddr, &len);

    printf("OROSCOPO\n");
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));

    str_cli(stdin, sockfd);

    close(sockfd);

    exit(0);
}

void str_cli(FILE *fp, int sockfd)
{
    fd_set fds;
    int fd_inp = fileno(fp);
    int maxfd = max(fd_inp, sockfd) + 1;
    int flag_fine_oroscopo = 0;
    char input_line[MAXLINE], recvline[MAXLINE];    

    FD_ZERO(&fds);
    FD_SET(fd_inp, &fds);
    FD_SET(sockfd, &fds);
    printf("\nSegno Zodiacale ('%s' x terminare):", QUIT_STRING);
    fflush(stdout);
    for(;;) {
	if(select(maxfd, &fds, NULL, NULL, NULL) < 0)
	    err_sys("select error");
	if(FD_ISSET(sockfd, &fds)) {
	    if(flag_fine_oroscopo = ReadFromSocketAndPrint(sockfd))
		printf("\nSegno Zodiacale ('%s' x terminare):", QUIT_STRING);
	} else FD_SET(sockfd, &fds);
	if(FD_ISSET(fd_inp, &fds) && !flag_fine_oroscopo) {
	    if(readline(fd_inp, input_line, MAXLINE) > 0) {
		writen(sockfd, input_line, strlen(input_line));
	    } else {
		return;
	    }
	} else FD_SET(fd_inp, &fds);
    }
}

// restituisce 1 se stampa la fine di un oroscopo selezionato dall'utente
int ReadFromSocketAndPrint(sockfd)
{
    int n;
    char recvline[MAXLINE];    

    if((n = readline(sockfd, recvline, MAXLINE)) == 0)
	err_quit("server terminated");
    if(!strcmp(QUIT_OROSCOPO, recvline)) {
	printf("--------------------------------------------\n");
	printf("Segno Zodiacale ('%s' x terminare):", QUIT_STRING);
	fflush(stdout);
	return 1;
    } else {
	if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
	fflush(stdout);
	return 0;
    }
}

// restituisce 1 se avviene una richiesta, 0 se l'utente decide di uscire
int PromptRichiesta(FILE *fp, int sockfd)
{
    char input_line[MAXLINE], recvline[MAXLINE];    

//    if(fgets(input_line, MAXLINE, fp) != NULL) {
    if(readline(fileno(fp), input_line, MAXLINE) > 0) {
	if(strcmp(input_line, QUIT_STRING)) {
	    writen(sockfd, input_line, strlen(input_line));
	    return 1;
	} else return 0;
    }
    return 0;
}

void LeggiRimanentiOroscopi(int sockfd, int count)
{	    
    int n;
    char recvline[MAXLINE];    

    while((n = readline(sockfd, recvline, MAXLINE)) > 0) {
	if(strcmp(QUIT_OROSCOPO, recvline)) {
	    printf("--------------------------------------------\n");
	    printf("Segno Zodiacale ('%s' x terminare):", QUIT_STRING);
	    count--;
	} else {
	    if(fputs(recvline, stdout) == EOF)  err_sys("fputs error");
	    fflush(stdout);
	}
    }
    if(n == 0 && count > 0) err_quit("server terminated 2");
}


















