#ifndef __shared_obj_t_h
#define __shared_obj_t_h

#include <rpc/rpc.h>
#include "service_t.h"
#include "list.h"

#define SO_DESCRIPTION "_my_description"
#define SO_SERVICES "_my_services"
#define SO_IS_CLOSABLE "_my_so_is_closable"

#define MAXSONAME 256

typedef struct shared_obj_t {
    void *handle;
    char *filename;
    char *description;
    bool_t is_closable;
    list list_svc;
} shared_obj_t;

void InitSharedObjType(shared_obj_t *so);

shared_obj_t *NewSharedObjType(void);
void PrintSharedObjType(shared_obj_t *so);
void DestroySharedObjType(void *so_p);
int xdr_shared_obj_t(XDR *x, shared_obj_t *so);

bool_t MakeSharedObjTypeFromFile(shared_obj_t *so, 
				 char *path, char *filename);


static char *_allocate_string(char *str);

#endif __shared_obj_t_h
