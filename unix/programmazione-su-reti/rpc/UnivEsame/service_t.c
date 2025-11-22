#include <rpc/rpc.h>
#include "list.h"
#include "service_t.h"

service_t *NewService(void)
{
    service_t *new_svc = (service_t *) malloc(sizeof(service_t));

    if(!new_svc) {
	fprintf(stderr, "malloc error in NewService\n");
	exit(1);
    }

    bzero(new_svc, sizeof(service_t));

    return new_svc;
}

void PrintService(service_t *svc)
{
    printf("\tNumber of service: %ld\n", svc->number);
    printf("\tDescription: %s\n", svc->descr);
    printf("\tCode: %s\n", svc->code);
    dprintf("\tName of function: %s\n", svc->funcname);
    printf("\tInput arguments: %s\n", svc->arg_in);
    dprintf("\tShared Object for input: %s\n", svc->so_in);
    printf("\tOutput arguments: %s\n", svc->arg_out);
    dprintf("\tShared Object for output: %s\n", svc->so_out);
    printf("\n");
}

void DestroyService(void *svc_p)
{
    service_t *svc = svc_p;
    free(svc->descr);
    free(svc->code);
    free(svc->funcname);
    free(svc->arg_in);
    free(svc->so_in);
    free(svc->arg_out);
    free(svc->so_out);
    free(svc);
}

int xdr_service_t(XDR *x, service_t *svc)
{
    if(!xdr_wrapstring(x, &svc->descr))
	return 0;

    if(!xdr_u_long(x, &svc->number))
	return 0;

    if(!xdr_wrapstring(x, &svc->code))
	return 0;

    if(!xdr_wrapstring(x, &svc->funcname))
	return 0;

    if(!xdr_wrapstring(x, &svc->arg_in))
	return 0;

    if(!xdr_wrapstring(x, &svc->so_in))
	return 0;

    if(!xdr_wrapstring(x, &svc->arg_out))
	return 0;

    if(!xdr_wrapstring(x, &svc->so_out))
	return 0;

    return 1;
}

service_t *NewServiceWith(unsigned long number, char *code, char *funcname, 
			  char *so_in, char *so_out,
			  char *descr, char *arg_in, char *arg_out)
{
    service_t *new_svc = (service_t *) malloc(sizeof(service_t));

    if(!new_svc) {
	fprintf(stderr, "malloc error in NewServiceWith\n");
	exit(1);
    }

    new_svc->number = number;
    new_svc->code = _allocate_string(code);
    new_svc->funcname = _allocate_string(funcname);
    new_svc->so_in = _allocate_string(so_in);
    new_svc->so_out = _allocate_string(so_out);
    new_svc->descr = _allocate_string(descr);
    new_svc->arg_in = _allocate_string(arg_in);
    new_svc->arg_out = _allocate_string(arg_out);

    return new_svc;
}


static char *_allocate_string(char *str)
{
    char *p = (char *) malloc((strlen(str) + 1) * sizeof(char));
    if(!p) {
        fprintf(stderr, "malloc error in _allocate_string\n");
        exit(1);
    }
    strcpy(p, str);
    return p;
}
