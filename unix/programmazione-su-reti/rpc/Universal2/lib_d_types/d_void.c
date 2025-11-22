#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>

char *new(void)
{
    return NULL;
}

int print(FILE *fp, char *obj)
{
    return 1;
}

int scan(FILE *fp, char *obj)
{
    return 1;
}

void destroy(char *obj)
{

}

int filter(XDR *x, int *obj)
{    
    return xdr_void();
}


