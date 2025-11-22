#ifndef __RMV_SERVICES_T_H
#define __RMV_SERVICES_T_H

#include <rpc/rpc.h>

typedef struct rmv_services_t {
    char *password;
    u_long svc;
    int remove_all;
} rmv_services_t;

void InitRemoveServices(rmv_services_t *rmv);
int xdr_rmv_services_t(XDR *x, rmv_services_t *rmv);

#endif //__RMV_SERVICES_T_H
