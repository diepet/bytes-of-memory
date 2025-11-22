#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>

char *new(void)
{
    char *c = malloc(sizeof(int));
    if(!c) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }
    return c;
}

int print(FILE *fp, char *obj)
{
    return fprintf(fp, "%d", *( (int *) obj ));
}

int scan(FILE *fp, char *obj)
{
    return fscanf(fp, "%d", (int *) obj);
}

void destroy(char *obj)
{
    free(obj);
}

int filter(XDR *x, int *obj)
{    
    return xdr_int(x, obj);
}


