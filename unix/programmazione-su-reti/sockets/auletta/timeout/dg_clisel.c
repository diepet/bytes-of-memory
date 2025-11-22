#include	"basic.h"

void
dg_cli(FILE *fp, int sockfd, const struct sockaddr *p_servaddr, socklen_t servlen)
{
	int		n;
	char		sendline[MAXLINE], recvline[MAXLINE + 1];
	char		buff[MAXLINE];
	socklen_t	len;
	struct sockaddr *p_replyaddr; /* memorizza l'indirizzo del datagram 
					  ricevuto dalla recvfrom */

	p_replyaddr = malloc(servlen);

	while (fgets(sendline, MAXLINE, fp) != NULL) {

	   sendto(sockfd, sendline, strlen(sendline), 0, p_servaddr, servlen);
	   len = servlen;

	   /* aspetta al più 5 secondi per ricevere la risposta del server */

	   if( (n = readable_timeo(sockfd, 5)) < 0 )
		err_sys("readable_timeo erro");
	   if( n == 0 ) 
		fprintf(stderr, "socket timeout\n");
	   else {
	        if( (n = recvfrom(sockfd, recvline, MAXLINE, 0, p_replyaddr, &len)) < 0 )
	           err_sys("recvfrom error");
	        if( (len != servlen) || memcmp(p_servaddr, p_replyaddr, len) != 0 ) {
                   struct sockaddr_in *sin = (struct sockaddr_in *) p_replyaddr;
		   fprintf(stderr, "risposta da %s ignorata\n", 
                        inet_ntop(AF_INET, &sin->sin_addr, buff, sizeof(buff)));
		   continue;
	      	}
	      	recvline[n] = 0;
	      	fputs(recvline, stdout);
	   }
	}
}
