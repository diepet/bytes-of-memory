#include	"basic.h"
#include	"prenota.h"

int
main(int argc, char **argv)
{
	int			listenfd, connfd, sockfd;
        int			i, maxi, maxfd;
        int			ready, client[FD_SETSIZE];
	char			buff[MAXLINE];
	char			studente[MAXLINE];
	char			matricola[MAXLINE];
        fd_set			rset, allset;
        ssize_t			n;
	struct sockaddr_in	servaddr, cliaddr;
	socklen_t		cliaddr_len;
	FILE                    *fp;


	if((fp = fopen(FILESTUDENTI, "rb")) == NULL)
	    err_sys("errore apertura file %s", FILESTUDENTI);

	if( (listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	    err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family      = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port        = htons(PORT);

	if( (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr))) < 0)
	    err_sys("bind error");

	if( listen(listenfd, LISTENQ) < 0 )
	    err_sys("listen error");

        maxfd = listenfd;   /* inzializza il numero di descrittori */
        maxi = -1;
        for ( i = 0; i < FD_SETSIZE; i++)
	    client[i] = -1; /* inizializza l'array client a -1 */
        FD_ZERO(&allset);   /* inizializza a zero tutti i descrittori */
	FD_SET(listenfd, &allset); /* setta il descrittore di ascolto */

	for ( ; ; ) {

	    rset = allset;  
		/* assegna l'insieme di descrittori che la select
                   deve controllare per leggibilità */
	    if( (ready = select(maxfd+1, &rset, NULL, NULL, NULL)) < 0 )
		 err_sys("select error");

	    if( FD_ISSET(listenfd, &rset) ) {
		/* se è arrivata una richiesta di connessione al socket di
                   ascolto viene invocata la accept e creato un socket di
                   connessione */
		cliaddr_len = sizeof(cliaddr);
		if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &cliaddr_len)) < 0)
		    err_sys("accept error");
		for(i = 0; i < FD_SETSIZE; i++)
		    if( client[i] < 0 ) {
			/* scrive il descrittore del nuovo socket nel primo
                           posto libero di client */
			client[i] = connfd;
			break;
		    }
		if( i == FD_SETSIZE ) /* non ci sono posti liberi in client */
		    err_quit("troppi client");
		FD_SET(connfd, &allset); /* setta connfd per la select */
		if( connfd > maxfd )
		    maxfd = connfd;
		if( i > maxi )
		    maxi = i;
		if( --ready <= 0 )
		    continue;
	    }

	    for( i = 0; i <= maxi; i++ ) {
                 /* controlla tutti i socket attivi per controllare se sono
		    leggibili */
	         if( (sockfd = client[i]) < 0 ) 
		     continue;
		 if ( FD_ISSET(sockfd, &rset) ) {
		      /* se sockfd è leggibile invoca la readline */
		      if ( (n = readline(sockfd, buff, MAXLINE)) == 0) {
			   /* connessione chiusa dall'altro endpoint */
			   close(sockfd);
			   /* rimuovi sockfd dalla lista di socket
                              che la select deve controllare */
			   FD_CLR(sockfd, &allset);
			   client[i] = -1; /* cancella sockfd da client */
		      }
		      else { // qua si pazzea
			  fseek(fp, 0, SEEK_SET);
			  buff[n - 1] = '\0';
			  while(fgets(studente, MAXLINE, fp) != NULL) {
			      sscanf(studente, "%s", matricola);
			      printf("Matricola letta:%s", matricola);
			      if(strcmp(matricola, buff) == 0) {
				  writen(sockfd, studente, strlen(studente));
				  break;
			      }
			  }
			  if(feof(fp)) {
			      sprintf(studente, "Matricola %s non trovata\n", buff);
			      writen(sockfd, studente, strlen(studente));
			  }
		      }
		      if ( --ready <= 0 )
			    break;
		 }
	    }
	}

}
