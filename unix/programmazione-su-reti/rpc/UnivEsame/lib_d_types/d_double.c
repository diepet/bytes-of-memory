#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>

char *new(void)
{
    char *c = malloc(sizeof(double));
    if(!c) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }
    return c;
}

int print(FILE *fp, char *obj)
{
    return fprintf(fp, "%f", *( (double *) obj ));
}

int scan(FILE *fp, char *obj)
{
    return fscanf(fp, "%lf", (double *) obj);
}

void destroy(char *obj)
{
    free(obj);
}

int filter(XDR *x, double *obj)
{    
    return xdr_double(x, obj);
}


