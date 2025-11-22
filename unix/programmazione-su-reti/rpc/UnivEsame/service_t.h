#ifndef __SERVICE_T_H
#define __SERVICE_T_H

#include <rpc/rpc.h>

typedef struct service_t {
    unsigned long number;
    char *code;
    char *funcname;
    char *so_in;
    char *so_out;
    char *descr;
    char *arg_in;
    char *arg_out;
} service_t;

service_t *NewService(void);
void PrintService(service_t *svc);
void DestroyService(void *svc_p);
int xdr_service_t(XDR *x, service_t *svc);

service_t *NewServiceWith(unsigned long number, char *code, char *funcname, 
			  char *so_in, char *so_out,
			  char *descr, char *arg_in, char *arg_out);


static char *_allocate_string(char *str);

#endif //__SERVICE_T_H
