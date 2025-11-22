/* include writen */
#include	"basic.h"

ssize_t		
writen(int fd, const void *vptr, size_t n)
{
/* scrive n byte sul descrittore fd. Riprova fino a quando i dati non
   sono disponibili. */

	size_t		nleft;    /* byte anora da scrivere */
	ssize_t		nwritten; /* byte scritti dall'ultima write */
	const char	*ptr;

	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		if ( (nwritten = write(fd, ptr, nleft)) <= 0) {
		   if (errno == EINTR)
		      /* richiama la write se la funzione è fallita perchè
			 nel buffer ptr non ci sono sufficienti byte. */
	              nwritten = 0;		
		   else
		      return(-1);	
		}

		nleft -= nwritten;
		ptr   += nwritten;
	}
	return(n);
        /* restituisce il numero di byte scritti. */
}
