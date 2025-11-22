#include	"basic.h"

void
dg_cli(FILE *fp, int sockfd, const struct sockaddr *p_servaddr, socklen_t servlen)
/* fp è il descrittore del file da cui prendere l'input. */
/* p_servaddr punta alla struct sockaddr contenente l'indirizzo del server. */
/* servlen contiene la lunghezza della struct sockaddr. */
{
	int		n;
	char		sendline[MAXLINE], recvline[MAXLINE + 1];
	char		buff[MAXLINE];
	socklen_t	len;
	struct sockaddr *p_replyaddr; /* memorizza l'indirizzo del datagram 
					  ricevuto dalla recvfrom */

	p_replyaddr = malloc(servlen);

	while (fgets(sendline, MAXLINE, fp) != NULL) {

	      /* spedisce una stringa di char all'indirizzo contenuto nella
		 struct puntata da p_servaddr. */

	      sendto(sockfd, sendline, strlen(sendline), 0, p_servaddr, servlen);

	      len = servlen;

	      /* salva nel buffer il contenuto del datagram ricevuto sulla
		 porta legata al socket. L'indirizzo del mittente è salvato
		 nella struct puntata da p_replyaddr. */

	      if( (n = recvfrom(sockfd, recvline, MAXLINE, 0, p_replyaddr, &len)) < 0 )
	          err_sys("recvfrom error");
	      /* se l'indirizzo del mittente del datagram è diverso da quello 
                 a cui il client ha spedito i suoi dati la risposta è scartata */
	      if( (len != servlen) || memcmp(p_servaddr, p_replyaddr, len) != 0 ) {
                  struct sockaddr_in *sin = (struct sockaddr_in *) p_replyaddr;
		  printf("risposta da %s ignorata\n", 
                        inet_ntop(AF_INET, &sin->sin_addr, buff, sizeof(buff)));
		  continue;
	      }

	      recvline[n] = 0;
	      fputs(recvline, stdout);
	}
}
