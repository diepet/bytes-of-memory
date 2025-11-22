#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>


int 
filtro(XDR *x, long *z)
{ return xdr_long(x,z); }

char *
new(void)
{
	char *c;
	c = malloc(sizeof(long));
	return c;

}

int
stampa(FILE * f, char * x)
{

	return fprintf(f,"%ld",*((long *)x));
}


int
scan(FILE * f, char * x)
{

	return fscanf(f,"%ld", (long *)x);
}

