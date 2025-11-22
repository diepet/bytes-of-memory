#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>


int 
filtro(XDR *x, double *z)
{

	return xdr_double(x,z);
}

char *
new(void)
{
	char *c;
	c = malloc(sizeof(double));
	return c;

}

int
stampa(FILE * f, char * x)
{

	return fprintf(f,"%f",*((double *)x));
}


int
scan(FILE * f, char * x)
{

	return fscanf(f,"%lf", (double *)x);
}

