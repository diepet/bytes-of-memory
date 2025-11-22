#include <malloc.h>
#include <rpc/rpc.h>
#include <stdio.h>
#include "../universal.h"

static char *_get_string_and_allocate(FILE *fp);

char *new(void)
{
    op_service *p = (op_service *) malloc(sizeof(op_service));

    if(!p) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }

    if(!(p->svc = (service *) malloc(sizeof(service)))) {
	fprintf(stderr, "malloc error in new\n");
	exit(1);
    }

    p->password = NULL;
    bzero(p->svc, sizeof(service));

    return (char *) p;
}

int print(FILE *fp, char *obj)
{
    op_service *p = (op_service *) obj;
    
    dprintf("Password: %s\n", p->password);
    printf("Number of service: %d\n", p->svc->number);
    printf("Description: %s\n", p->svc->descr);
    printf("Name of function: %s\n", p->svc->funcname);
    printf("Input arguments: %s\n", p->svc->arg_in);
    dprintf("Shared Object for input: %s\n", p->svc->arg_in);
    printf("Output arguments: %s\n", p->svc->arg_out);
    dprintf("Shared Object for output: %s\n", p->svc->arg_out);
    printf("\n");

    return 1;
}

int scan(FILE *fp, char *obj)
{
    op_service *p = (op_service *) obj;

    printf("Get password: ");
    p->password = _get_string_and_allocate(fp);
    printf("Insert a description of service:\n");
    p->svc->descr = _get_string_and_allocate(fp);
    printf("Insert number of service: ");
 
    { char buf[64];
    p->svc->number = atol(fgets(buf, 64, stdin));
    }
     
//    fscanf(fp, "%ld\n", &(p->svc->number));
    printf("Insert function name: ");
    p->svc->funcname = _get_string_and_allocate(fp);
    printf("Insert input arguments:\n");
    p->svc->arg_in = _get_string_and_allocate(fp);
    printf("Insert file name of the input shared object:\n");
    p->svc->so_in = _get_string_and_allocate(fp);
    printf("Insert output arguments:\n");
    p->svc->arg_out = _get_string_and_allocate(fp);
    printf("Insert file name of the output shared object:\n");
    p->svc->so_out = _get_string_and_allocate(fp);

    print(fp, obj);

    return 1;
}

void destroy(char *obj)
{
    op_service *p = (op_service *) obj;

    free(p->password);
    free(p->svc->descr);
    free(p->svc->funcname);
    free(p->svc->arg_in);
    free(p->svc->so_in);
    free(p->svc->arg_out);
    free(p->svc->so_out);
    free(p->svc);
    free(p);
}

int filter(XDR *x, op_service *p)
{
    if(!xdr_wrapstring(x, &p->password))
       return 0;

    if(!xdr_wrapstring(x, &p->svc->descr))
	return 0;

    if(!xdr_u_long(x, &p->svc->number))
	return 0;

    if(!xdr_wrapstring(x, &p->svc->funcname))
	return 0;

    if(!xdr_wrapstring(x, &p->svc->arg_in))
	return 0;

    if(!xdr_wrapstring(x, &p->svc->so_in))
	return 0;

    if(!xdr_wrapstring(x, &p->svc->arg_out))
	return 0;

    if(!xdr_wrapstring(x, &p->svc->so_out))
	return 0;
    

    return 1;
}

static char *_get_string_and_allocate(FILE *fp)
{
    char buff[256];
    char *p;
    int n;

    fgets(buff, 256, fp);
    buff[n = strlen(buff) - 1] = '\0';
    if(!(p = (char *) malloc(n * sizeof(char)))) {
	fprintf(stderr, "malloc error in _get_string_and_allocate\n");
	exit(1);
    }
    strcpy(p, buff);
    return p;
}







