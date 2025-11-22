#include <rpc/rpc.h>
#include "list.h"
#include "service.h"

service *NewService(void)
{
    service *new_svc = (service *) malloc(sizeof(service));

    if(!new_svc) {
	fprintf(stderr, "malloc error in NewService\n");
	exit(1);
    }

    bzero(new_svc, sizeof(service));

    return new_svc;
}

void PrintService(service *svc)
{
    printf("Number of service: %ld\n", svc->number);
    printf("Description: %s\n", svc->descr);
    printf("Name of function: %s\n", svc->funcname);
    printf("Input arguments: %s\n", svc->arg_in);
    dprintf("Shared Object for input: %s\n", svc->so_in);
    printf("Output arguments: %s\n", svc->arg_out);
    dprintf("Shared Object for output: %s\n", svc->so_out);
    printf("\n");
}

void DestroyService(void *svc_p)
{
    service *svc = svc_p;
    free(svc->descr);
    free(svc->funcname);
    free(svc->arg_in);
    free(svc->so_in);
    free(svc->arg_out);
    free(svc->so_out);
    free(svc);
}

int xdr_service(XDR *x, service *svc)
{
    if(!xdr_wrapstring(x, &svc->descr))
	return 0;

    if(!xdr_u_long(x, &svc->number))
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
