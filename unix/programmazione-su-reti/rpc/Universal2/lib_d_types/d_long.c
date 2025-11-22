#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>

char *new(void)
{
    char *c = malloc(sizeof(long));
    if(!c) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }
    return c;
}

int print(FILE *fp, char *obj)
{
    return fprintf(fp, "%ld", *( (long *) obj ));
}

int scan(FILE *fp, char *obj)
{
    return fscanf(fp, "%ld", (long *) obj);
}

void destroy(char *obj)
{
    free(obj);
}

int filter(XDR *x, long *obj)
{    
    return xdr_long(x, obj);
}


