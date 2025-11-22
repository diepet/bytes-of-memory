#include	"basic.h"

ssize_t
my_read(int fd, char *ptr);

ssize_t
readline(int fd, void *vptr, size_t maxlen)
{

/* utilizza la my_read per leggere un intera riga. */

	int	n, rc;
	char	c, *ptr;

	ptr = vptr;
	for (n = 1; n < maxlen; n++) {
//	    if ( (rc = my_read(fd, &c)) == -1) 
	    if ( (rc = read(fd, &c, 1)) == -1) 
                return (-1);    /* errore, errno settato dalla read() */
            if ( rc == 0 ) {
		   if (n == 1)
			return(0);	/* EOF, non ha letto nulla */
	           else
			break;		/* EOF, ha letto qualcosa */
            }
	    else {
		*ptr++ = c;
		if (c == '\n')
		   break;	/* legge il newline, come la fgets() */
            } 
	}

	*ptr = 0;	/* inserisce uno 0 per indicare la fine dell'input, come la fgets() */
	return(n);
        /* restituisce il numero di byte letti */
}
