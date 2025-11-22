#include <stdio.h>

char *euro_in_lire(char *euro)
{
    double e = *((double *) euro);
    long *l = (long *) malloc(sizeof(long));

    if(!l) {
	fprintf(stderr, "malloc error in euro_in_lire\n");
	exit(1);
    }
    
    *l = e * 1936.27;

    return (char *) l;
}
