#ifndef __SERVICE_H
#define __SERVICE_H

#include <rpc/rpc.h>

typedef struct service {
    char *descr;
    unsigned long number;
    char *funcname;
    char *arg_in;
    char *so_in;
    char *arg_out;
    char *so_out;
} service;

service *NewService(void);
void PrintService(service *svc);
void DestroyService(void *svc_p);
int xdr_service(XDR *x, service *svc);


#endif //__SERVICE_H
