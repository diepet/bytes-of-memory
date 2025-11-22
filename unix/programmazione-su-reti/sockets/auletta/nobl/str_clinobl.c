#include	"basic.h"
#include	"echo.h"

/* str_cli non bloccante */

void
str_cli(FILE *fp, int sockfd)
{
	int		maxfdp1, val, stdineof;
	ssize_t		n, nwritten;
	fd_set		rset, wset;
	char		to[MAXLINE], fr[MAXLINE];
	char		*toiptr, *tooptr, *friptr, *froptr;

/* 
to da stdin a socket
        tooptr ptr a primo byte che puo' essere mandato al server
        toiptr ptr a primo byte libero in cui scrivere da stdin

fr da socket a stdout
        froptr ptr a primo byte che puo' essere mandato su stdout
        friptr ptr a primo byte libero in cui scrivere dal socket
*/

/* rende scokfd, stdin e stdout non bloccanti con la fcntl */

	val = fcntl(sockfd, F_GETFL, 0);
	fcntl(sockfd, F_SETFL, val | O_NONBLOCK);

	val = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, val | O_NONBLOCK);

	val = fcntl(STDOUT_FILENO, F_GETFL, 0);
	fcntl(STDOUT_FILENO, F_SETFL, val | O_NONBLOCK);

	/* initialize i puntatori dei buffer */ 
	toiptr = tooptr = to;		
	friptr = froptr = fr;
	stdineof = 0;

	maxfdp1 = MAX(MAX(fileno(stdin), fileno(stdout)), sockfd) + 1;
	for ( ; ; ) {
	/* costruisce gli insiemi di descrittori rset e wset per la select */
		FD_ZERO(&rset);
		FD_ZERO(&wset);
		if (stdineof == 0 && toiptr < &to[MAXLINE])
		    FD_SET(STDIN_FILENO, &rset);    /* lettura da stdin */
		if (friptr < &fr[MAXLINE]) 		    
		    FD_SET(sockfd, &rset);          /* lettura da socket */ 
	        if (tooptr != toiptr)		      		
		    FD_SET(sockfd, &wset);	   /* scrittura su socket */
		if (froptr != friptr)  	
		    FD_SET(STDOUT_FILENO, &wset);  /* scrittura su stdout */

		if (select(maxfdp1, &rset, &wset, NULL, NULL) < 0 )
		    err_sys("select error");

		/* verifica se ci sono dati da leggere da stdin.  Se ci sono
		   ne legge al più quanti ne entrano nel buffer to. */
		if (FD_ISSET(fileno(stdin), &rset)) {
		    if ( (n = read(fileno(stdin), toiptr, &to[MAXLINE] -
toiptr)) < 0) {
 			if (errno != EWOULDBLOCK)
			    err_sys("read error on stdin");
		    } 
    		    else if (n == 0) {
			    fprintf(stderr, "EOF on stdin\n");
			    stdineof = 1;	 		    
			    if (tooptr == to)
				shutdown(sockfd, SHUT_WR);/* manda il FIN */
			 } 
			 else {
				fprintf(stderr, "read %d bytes from stdin\n", n);
				toiptr += n;	
				FD_SET(sockfd, &wset);	 		
			 }
		}

		/* verifica se ci sono dati da leggere dal socket.  Se ci sono
		   ne legge al più quanti ne entrano nel buffer from. */
		if (FD_ISSET(sockfd, &rset)) {
		    if ( (n = read(sockfd, friptr, &fr[MAXLINE] - friptr)) <
0) { 		
		    	if (errno != EWOULDBLOCK)
				err_sys("read error on socket");

	            } 
		    else if (n == 0) {
			   fprintf(stderr, "EOF on socket\n");
			   if (stdineof)
				return;	   /* terminazione normale */
			   else 				
				err_quit("str_cli: server terminated
prematurely"); 	 	   			 
			 }  	
	   		 else {
			    fprintf(stderr, "read %d bytes from socket\n",n); 				
			    friptr += n;		
			    FD_SET(fileno(stdout), &wset); 	
	  		 } 		    
		}

		/* verifica se ci sono dati da scrivere su stdout.  Se non ci
		   sono riporta i puntatori all'inizio del buffer */ 
		if (FD_ISSET(fileno(stdout), &wset) && 
				( (n = friptr - froptr) > 0)) { 	      
      		    if ( (nwritten = write(fileno(stdout), froptr, n)) < 0) {
			  if (errno != EWOULDBLOCK)  	 	
				err_sys("write error to stdout");
		    } 
		    else {
			  fprintf(stderr, "wrote %d bytes to stdout\n",
								nwritten);
 			  froptr += nwritten;	 	
			  /* se nel buffer non ci sono byte da inviare a stdout
			     riporta i puntatori all'inizio del buffer */
	   	          if (froptr == friptr) 	
				froptr = friptr = fr;			    
		    }
		}

		/* verifica se ci sono dati da scrivere sul socket.  Se non ci
		   sono riporta i puntatori all'inizio del buffer */ 
		if (FD_ISSET(sockfd, &wset) && ( (n = toiptr - tooptr) > 0)) {
		    if ( (nwritten = write(sockfd, tooptr, n)) < 0) {
			  if (errno != EWOULDBLOCK)
				err_sys("write error to socket");
		    } 
		    else {
			 fprintf(stderr, "wrote %d bytes to socket\n",
								nwritten);
			 tooptr += nwritten;	
			  /* se nel buffer non ci sono byte da inviare a stdout
			     riporta i puntatori all'inizio del buffer */
			 if (tooptr == toiptr) {
				toiptr = tooptr = to;
				if (stdineof)
				    shutdown(sockfd, SHUT_WR); /* manda il FIN */ 			 } 			
		    }
		}
	}
} 
