#include "rmv_services_t.h"

void InitRemoveServices(rmv_services_t *rmv)
{
    rmv->password = NULL;
    rmv->svc = 0;
    rmv->remove_all = 0;
}

int xdr_rmv_services_t(XDR *x, rmv_services_t *rmv)
{
    if(!xdr_wrapstring(x, &rmv->password))
	return 0;

    if(!xdr_u_long(x, &rmv->svc))
	return 0;

    if(!xdr_int(x, &rmv->remove_all))
	return 0;

    return 1;
}
