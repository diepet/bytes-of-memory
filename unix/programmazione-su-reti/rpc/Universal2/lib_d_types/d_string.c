#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>

static char *_get_string_and_allocate(FILE *fp);

char *new(void)
{
    char **c = (char **) malloc(sizeof(char **));
    if(!c) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }
    *c = NULL;
    return (char *)c;
}

int print(FILE *fp, char *obj)
{
    return fprintf(fp, "%s", *( (char **) obj ));
}

int scan(FILE *fp, char *obj)
{
    char **c = (char **) obj;

    *c = _get_string_and_allocate(fp);

    return 1;
}

void destroy(char *obj)
{
    char **c = (char **) obj;

    free(*c);
    free(c);
}

int filter(XDR *x, char **obj)
{    
    return xdr_wrapstring(x, obj);
}

static char *_get_string_and_allocate(FILE *fp)
{
    char buff[256];
    char *p;
    int n;

    fgets(buff, 256, fp);
    buff[(n = strlen(buff))] = '\0';
    if(!(p = (char *) malloc(n * sizeof(char)))) {
	fprintf(stderr, "malloc error in _get_string_and_allocate\n");
	exit(1);
    }
    strcpy(p, buff);
    return p;
}
