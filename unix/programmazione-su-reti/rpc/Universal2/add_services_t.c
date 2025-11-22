#include "add_services_t.h"

void InitAddServicesType(add_services_t *add_svcs)
{
    add_svcs->password = NULL;
    add_svcs->so_filename = NULL;
    add_svcs->so.size = 0;
    add_svcs->so.content = NULL;
}

void DestroyAddServicesType(add_services_t *add_svcs)
{
    free(add_svcs->password);
    free(add_svcs->so_filename);
    free(add_svcs->so.content);
}

int xdr_add_services_t(XDR *x, add_services_t *add_svcs)
{
    if(!xdr_wrapstring(x, &add_svcs->password))
	return 0;
    
    if(!xdr_wrapstring(x, &add_svcs->so_filename))
	return 0;
    
    if(!xdr_file_t(x, &add_svcs->so))
	return 0;

    return 1;
}
