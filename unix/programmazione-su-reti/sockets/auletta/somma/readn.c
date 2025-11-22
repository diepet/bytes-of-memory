#include	"basic.h"

ssize_t		
readn(int fd, void *vptr, size_t n)
{

/* legge n byte dal descrittore fd. Riprova fino a quando i dati non
   sono disponibili. */

	size_t	nleft;	/* byte che rimangono da leggere */
	ssize_t	nread;	/* byte letti dall'ultima read */
	char	*ptr;

	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		if ( (nread = read(fd, ptr, nleft)) < 0) {
	           if (errno == EINTR)
		      /* richiama la read se la funzione è fallita 
		         perchè non ci sono sufficienti dati da leggere */
		      nread = 0;		
		   else
		      return(-1);
		} 
                else 
		   if (nread == 0)
                      /* se la read ha restituito 0 ha letto l'EOF */
		   break;			

		nleft -= nread;
		ptr   += nread;
	}
	return(n - nleft);		
        /* restituisce il numero di byte letti ( >= 0 ) */
}
