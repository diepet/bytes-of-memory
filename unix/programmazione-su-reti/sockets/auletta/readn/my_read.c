#include	"basic.h"

static ssize_t
my_read(int fd, char *ptr)
{

/* legge tutti i dati disponibili nel buffer in una sola volta e poi li
   esamina un byte per volta. La read, invece, legge un byte per volta. */

	static int	read_cnt = 0;  /* numero di byte letti */
	static char	read_buf[MAXLINE]; /* buffer per mantenere i dati letti */
	static char	*read_ptr; /* puntatore al prossimo byte da leggere */

	if (read_cnt <= 0) {
                /* se non ci sono byte disponibili nel buffer chiama la read. */
		while ( (read_cnt = read(fd, read_buf, sizeof(read_buf))) < 0) 
                      /* se la read fallisce perchè non ci sono sufficienti
                         dati riprova, altrimenti esce. */
		      if (errno != EINTR)
			  return(-1);
		if (read_cnt == 0)
		      return(0);
		read_ptr = read_buf;
	}

	/* legge il prossimo byte dal buffer e decrementa il numero dei byte 
           disponibili */
	read_cnt--;
	*ptr = *read_ptr++;
	return(1);
}

