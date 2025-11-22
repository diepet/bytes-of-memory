#include "myfunc.h"
#include "impicct.h"
#include "impic_client.h"

int str_cli(FILE *fp, int sockfd);
void StampaTentativi(int tentativi);
int LeggiRisultatoTentativo(int sockfd, int *res, int *tentativi);
int LeggiParola(int sockfd, char *word);
int TentativoUtente(FILE *fp, int sockfd);
int PlayAgain(int sockfd);

void StringToUpper(char *s);

int main(int argc, char *argv[])
{
    int len;
    int sockfd;
    char address[20];
    struct sockaddr_in servaddr, cliaddr;
    int flag;

    if(argc != 2)
	err_quit("Uso: impicct <IP Server address>");

    sockfd = Socket(AF_INET, SOCK_STREAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMPICCT_PORT);
    if(inet_pton(AF_INET, argv[1], (struct in_addr *) &servaddr.sin_addr) <= 0)
	err_quit("Error IP address");

    Connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    len = sizeof(cliaddr);
    Getsockname(sockfd, (struct sockaddr *) &cliaddr, &len);

    len = sizeof(servaddr);
    Getpeername(sockfd, (struct sockaddr *) &servaddr, &len);

    printf("IMPICCT!!\n");
    printf("Client %s at port %d connected to server %s at port %d\n", 
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
	   ntohs(cliaddr.sin_port),
	   inet_ntop(AF_INET, &servaddr.sin_addr, address, 20), 
	   ntohs(servaddr.sin_port));

    while(flag = str_cli(stdin, sockfd));

    close(sockfd);

    exit(0);
}

int str_cli(FILE *fp, int sockfd)
{
    char input[MAXLINE];
    char word[MAXLINE];
    int comando;

    int res, tentativi_rimanenti;

    LeggiRisultatoTentativo(sockfd, &res, &tentativi_rimanenti);
    if(res != INIT_GAME) return 0;
    StampaTentativi(tentativi_rimanenti);
    LeggiParola(sockfd, word);
    printf("La stringa da indovinare è: %s", word);
    while(1) {
	comando = TentativoUtente(stdin, sockfd);
	if(comando == 0) {
	    // res ---> #trovati
	    LeggiRisultatoTentativo(sockfd, &res, &tentativi_rimanenti);
	    StampaTentativi(tentativi_rimanenti);
	    if(res > 0)
		LeggiParola(sockfd, word);
	    if(res == WIN_GAME) {
		LeggiParola(sockfd, word);
		printf("Complimenti hai vinto!!\n");
		printf("La stringa da indovinare è: %s", word);
		return PlayAgain(sockfd);
	    }
	    if(tentativi_rimanenti == 0) {
		printf("Mi dispiace hai perso!\n");
		LeggiParola(sockfd, word);
		printf("La stringa da indovinare era: %s", word);
		return PlayAgain(sockfd);
	    }
	    printf("La stringa da indovinare è: %s", word);
	} else {
	    // res ---> successo o cattiva scelta
	    LeggiRisultatoTentativo(sockfd, &res, &tentativi_rimanenti);
	    StampaTentativi(tentativi_rimanenti);;
	    if(res == WIN_GAME) {
		LeggiParola(sockfd, word);
		printf("Complimenti hai vinto!!\n");
		printf("La stringa da indovinare è: %s", word);
		return PlayAgain(sockfd);
	    }
	    if(tentativi_rimanenti == 0) {
		StampaTentativi(tentativi_rimanenti);
		printf("Mi dispiace hai perso!\n");
		LeggiParola(sockfd, word);
		printf("La stringa da indovinare era: %s", word);
		return PlayAgain(sockfd);
	    }
	    printf("La stringa da indovinare è: %s", word);
	}
    }
}

void StampaTentativi(int tentativi)
{
    printf("Tentativi possibili:%d%s", tentativi, uomo[tentativi]);
}

int LeggiRisultatoTentativo(int sockfd, int *res, int *tentativi)
{
    char buffer[MAXLINE];

    if(readline(sockfd, buffer, MAXLINE) > 0)
	*res = atoi(buffer);
    else err_sys("server terminato");

    if(readline(sockfd, buffer, MAXLINE) > 0)
       *tentativi = atoi(buffer);
    else
	err_sys("server terminato");
}

int LeggiParola(int sockfd, char *word)
{
    if(readline(sockfd, word, MAXLINE) < 0)
	err_sys("server terminato");
}

int TentativoUtente(FILE *fp, int sockfd)
{
    char input[MAXLINE];

    while(1) {
	printf("\nInserisci il caratteri o la stringa da indovinare:");
	if(fgets(input, MAXLINE, fp) != NULL)
	    break;
	else 
	    printf("\n");
    }

    StringToUpper(input);

    if(writen(sockfd, input, strlen(input)) < 0)
	err_sys("server terminato");

    if(strlen(input) == 2) return 0;
    else return 1;
}

int PlayAgain(int sockfd)
{
    char input[MAXLINE];
    
    printf("Vuoi giocare ancora? (y/n):");
    fgets(input, MAXLINE, stdin);
    writen(sockfd, input, strlen(input));
    return (input[0] == 'y' || input[0] == 'Y');
}

void StringToUpper(char *s)
{
    for(; *s != '\0'; s++) *s = toupper(*s);
}
