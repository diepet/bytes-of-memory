#include "myfunc.h"
#include "impicct.h"
#include "impic_server.h"

#define N_TENTATIVI 6

void InizializzaClient(int clientfd, char *indovina, int max_tentativi);
void ScanClientList(fd_list list_connected, fd_set *connected, unsigned int toserve);
int GestisciClient(fd_list cur);
void CloseClient(fd_list cur);
void ScegliStringa(char *filename, char *s);
off_t LunghezzaFile(int fd);
long Random(long inf, long sup);

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int len;
    char address[20];
    char indovina[MAXLINE];
    fd_set connected;
    fd_list list_connected;
    int maxfd;
    int selected;

    listenfd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(IMPICCT_PORT);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    Listen(listenfd, LISTENQ);

    FD_ZERO(&connected);
    list_connected = MakeList(listenfd);

    for(;;) {
	maxfd = MakeSetFromList(&connected, list_connected);
	FD_SET(listenfd, &connected);
	selected = Select(maxfd, &connected, NULL, NULL, NULL);
	if(FD_ISSET(listenfd, &connected)) {
	    if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
		err_sys("Accepting error");
	    printf("\nImpicct Server: Connection by %s from its port %d accepted\n", 
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));
	    ScegliStringa(FILE_PAROLE, indovina);
	    InsertInList(list_connected, connfd, indovina, N_TENTATIVI);
	    InizializzaClient(connfd, indovina, N_TENTATIVI);
	    selected--;
	}
	if(selected > 0) {
	    ScanClientList(list_connected, &connected, selected);
	}
    }
}

void InizializzaClient(int clientfd, char *indovina, int max_tentativi)
{
    char str[MAXLINE];
    int i, len = strlen(indovina);
    char buffer[MAXLINE];

    for(i=0; i<len; i++) str[i] = '_';
    str[len] = '\0';

    sprintf(buffer, "%d\n%d\n%s\n", INIT_GAME, max_tentativi, str);
    if(writen(clientfd, buffer, strlen(buffer)) < 0)
	err_sys("errore writen");
}

void ScanClientList(fd_list list_connected, fd_set *connected, unsigned int toserve)
{
    fd_list prev = list_connected, cur = NextOf(list_connected);
    int cur_fd;
    char *cur_indovina;
    int cur_tentativi;
    int is_disconnected;
    
    while(cur && toserve > 0) {
	if(FD_ISSET(Filed(cur), connected)) {
	    is_disconnected = GestisciClient(cur);
	    if(is_disconnected) {
		CloseClient(cur);
		RemoveFromListNextOf(prev);
		cur = prev;
	    }
	    toserve--;
	}
	prev = cur;
	cur = NextOf(cur);
    }
}

int GestisciClient(fd_list cur)
{
    char recvline[MAXLINE], sendline[MAXLINE];
    int sockfd = Filed(cur);
    int trovati;

    if(CaratteriIndovinati(cur) < strlen(StringaDaIndovinare(cur)) &&
       TentativiRimanenti(cur) > 0) {
	if(readline(sockfd, recvline, MAXLINE) > 0) {
	    if(strlen(recvline) == 2) { // riceve carattere
		trovati = ControllaCarattere(cur, recvline[0]);
		if(trovati > 0) {
		    if(CaratteriIndovinati(cur) < strlen(StringaDaIndovinare(cur)))
			sprintf(sendline, "%d\n%d\n%s\n",
				trovati,
				TentativiRimanenti(cur),
				StringaDaIndovinare(cur));
		    else
			sprintf(sendline, "%d\n%d\n%s\n",
				WIN_GAME,
				TentativiRimanenti(cur),
				StringaDaIndovinare(cur));
		    if(writen(sockfd, sendline, strlen(sendline)) < 0)
			err_sys("errore writen");
		} else {
		    DecrementaTentativi(cur);
		    if(TentativiRimanenti(cur) > 0)
			sprintf(sendline, "%d\n%d\n",
				trovati,
				TentativiRimanenti(cur));
		    else
			sprintf(sendline, "%d\n%d\n%s\n",
				trovati,
				TentativiRimanenti(cur),
				StringaScoperta(cur));
		    if(writen(sockfd, sendline, strlen(sendline)) < 0)
			err_sys("errore writen");
		}
	    } else if(strlen(recvline) > 2) { // riceve stringa
		recvline[strlen(recvline) - 1] = '\0';
		if(ControllaStringa(cur, recvline)) {
		    sprintf(sendline, "%d\n%d\n%s\n", 
			    WIN_GAME, 
			    TentativiRimanenti(cur),
			    StringaDaIndovinare(cur));
		    if(writen(sockfd, sendline, strlen(sendline)) < 0)
			err_sys("errore writen");
		} else {
		    DecrementaTentativi(cur);
		    if(TentativiRimanenti(cur) > 0)
			sprintf(sendline, "%d\n%d\n",
				BAD_CHOOSE,
				TentativiRimanenti(cur));
		    else
			sprintf(sendline, "%d\n%d\n%s\n",
				BAD_CHOOSE,
				TentativiRimanenti(cur),
				StringaScoperta(cur));
		    if(writen(sockfd, sendline, strlen(sendline)) < 0)
			err_sys("errore writen");
		}
	    } else { // riceve '\n'
		    sprintf(sendline, "0\n%d\n",TentativiRimanenti(cur));
		    if(writen(sockfd, sendline, strlen(sendline)) < 0)
			err_sys("errore writen");
	    }
	} else return 1;
    } else { // se partita precedente terminata
	if(readline(sockfd, recvline, MAXLINE) > 0) {
	    if(recvline[0] == 'y' || recvline[0] == 'Y') {
		ScegliStringa(FILE_PAROLE, sendline);
		SettaStringaDaIndovinare(cur, sendline);
		SettaTentativi(cur, N_TENTATIVI);
		InizializzaClient(sockfd, sendline, N_TENTATIVI);
		return 0;
	    }
	}
	return 1;
    }
    return 0;
}

void CloseClient(fd_list cur)
{
    int len;
    int sockfd = Filed(cur);
    struct sockaddr_in cliaddr;
    char address[20];

    len = sizeof(cliaddr);
    Getpeername(sockfd, (struct sockaddr *) &cliaddr, &len);
    printf("Impicct Server: Connection by %s from its port %d terminated\n",
	   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20),
	   ntohs(cliaddr.sin_port));
    close(sockfd);
}

void ScegliStringa(char *filename, char *s)
{
    FILE *fp;
    char ch;
    off_t len, random_pos;
    char parola[MAXLINE];

    if((fp = fopen(filename, "rb")) == NULL)
	err_sys("errore apertura file parole");
    
    len = LunghezzaFile(fileno(fp));
    if(len < 2) err_sys("file %s vuoto", filename);

    random_pos = Random(0, len - 1 - strlen(STRINGA_FINE_FILE));
    if(fseek(fp, random_pos, SEEK_SET) == -1)
	err_sys("errore lseek");

    if(fgets(parola, MAXLINE, fp) == NULL) err_sys("errore fgets");
    if(fgets(parola, MAXLINE, fp) == NULL) err_sys("errore fgets");
    if(strcmp(parola, STRINGA_FINE_FILE) == 0) {
	fseek(fp, 0, SEEK_SET);
	if(fgets(parola, MAXLINE, fp) < 0) err_sys("errore fgets");
    }
    fclose(fp);
    
    parola[strlen(parola) - 1] = '\0';
    strcpy(s, parola);
}

off_t LunghezzaFile(int fd)
{
    off_t current, last;

    if((current = lseek(fd, 0, SEEK_CUR)) == -1)
	err_sys("errore lseek");
    if((last = lseek(fd, 0, SEEK_END)) == -1)
	err_sys("errore lseek");
    if(lseek(fd, current, SEEK_SET) == -1)
	err_sys("errore lseek");
    return last;
}

long Random(long inf, long sup)
{
    return inf + (random() % (sup - inf + 1));
}
