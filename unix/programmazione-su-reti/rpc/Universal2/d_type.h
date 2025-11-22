#ifndef __D_TYPE_H
#define __D_TYPE_H

#include <rpc/rpc.h>

#define MAXDTYPENAME 256

typedef struct d_type {
    void *handle;
    char *(*new)(void);
    int (*print)(FILE *fp, char *obj);
    int (*scan)(FILE *fp, char *obj);
    void (*destroy)(char *obj);
    xdrproc_t filter;
} d_type;

d_type *MakeDynamicType(char *path_so, char *file_so);

#endif
