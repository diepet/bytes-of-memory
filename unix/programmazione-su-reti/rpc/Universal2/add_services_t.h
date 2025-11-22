#ifndef __add_services_t_h
#define __add_services_t_h

#include "shared_obj_t.h"
#include "file_t.h"

typedef struct add_services_t {
    char *password;
    char *so_filename;
    file_t so;
} add_services_t;

void InitAddServicesType(add_services_t *add_svcs);
void DestroyAddServicesType(add_services_t *add_svcs);
int xdr_add_services_t(XDR *x, add_services_t *add_svcs);

#endif // __add_services_t_h
