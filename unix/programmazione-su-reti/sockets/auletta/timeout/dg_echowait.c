#include	"basic.h"

void
dg_echo(int sockfd, struct sockaddr *p_cliaddr, socklen_t clilen)
{
	int		n, x;
	socklen_t	len;
	char		mesg[MAXLINE];

	for ( ; ; ) {
		len = clilen;
		if( (n = recvfrom(sockfd, mesg, MAXLINE, 0, p_cliaddr, &len)) < 0)
			err_sys("recvfrom error");

		/* memorizza nell'oggetto puntato da p_cliaddr l'indirizzo del
		   client che ha spedito il datagram. L'indirizzo è passato
		   alla sendto per spedire la risposta.*/

		x = rand() % 10;
		fprintf(stderr, "attesa di %d secondi\n", x);
		sleep(x);

		/* attende un numero di secondi scelto a caso tra 0 e 10 
		   prima di inviare la risposta */		

		if( sendto(sockfd, mesg, n, 0, p_cliaddr, len) != n )
			err_sys("sendto error");
	}
}
