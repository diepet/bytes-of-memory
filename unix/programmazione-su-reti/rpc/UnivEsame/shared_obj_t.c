#include <dlfcn.h>
#include "shared_obj_t.h"


void InitSharedObjType(shared_obj_t *so)
{
    so->handle = NULL;
    so->filename = NULL;
    so->description = NULL;
    InitList(&so->list_svc, sizeof(service_t), (new_proc_t) NewService, 
	     DestroyService, (xdrproc_t) xdr_service_t);    
}

shared_obj_t *NewSharedObjType(void)
{
    shared_obj_t *new_so = malloc(sizeof(shared_obj_t));

    if(!new_so) {
	fprintf(stderr, "malloc error in NewSharedObjType\n");
	exit(1);
    }
    
    new_so->handle = NULL;
    new_so->filename = NULL;
    new_so->description = NULL;
    InitList(&new_so->list_svc, sizeof(service_t), (new_proc_t) NewService, 
	     DestroyService, (xdrproc_t) xdr_service_t);

    return new_so;
}

void PrintSharedObjType(shared_obj_t *so)
{
    service_t *svc;

    printf("\n");
#ifdef DEBUG
    printf("File: %s\n", so->filename);
#endif
    printf("Description: %s\n", so->description);
    printf("\n");
    for_each_obj_in_list(svc, so->list_svc)
	PrintService(svc);
}


void DestroySharedObjType(void *so_p)
{
    shared_obj_t *so = so_p;

    free(so->filename);
    free(so->description);
    DestroyList(&so->list_svc);
    free(so);
}

int xdr_shared_obj_t(XDR *x, shared_obj_t *so)
{
    if(!xdr_wrapstring(x, &so->filename))
	return 0;

    if(!xdr_wrapstring(x, &so->description))
	return 0;

    if(!xdr_list(x, &so->list_svc))
	return 0;
    
    return 1;
}

bool_t MakeSharedObjTypeFromFile(shared_obj_t *so, 
				 char *path, char *filename)
{
    service_t *sp;
    service_t *new_svc;
    char *error;
    char *p_description;
    char pathname[MAXSONAME];
    
    sprintf(pathname, "%s%s", path, filename);

    if(!(so->handle = dlopen(pathname, RTLD_LAZY))) {
        fprintf(stderr, "Cannot open shared library %s\n",
                pathname);
        fputs(dlerror(), stderr);
        return 0;
    }
    
    p_description = dlsym(so->handle, SO_DESCRIPTION);
    if ((error = dlerror()) != NULL)  {
        fprintf(stderr, "%s %s\n", SO_DESCRIPTION, error);
	dlclose(so->handle);
	so->handle = NULL;
        return 0;
    }
    so->description = _allocate_string(p_description);

    sp = dlsym(so->handle, SO_SERVICES);
    if ((error = dlerror()) != NULL)  {
        fprintf(stderr, "%s %s\n", SO_SERVICES, error);
	dlclose(so->handle);
	so->handle = NULL;
        return 0;
    }

    while(sp->number > 0) {
	new_svc = NewServiceWith(sp->number, sp->code, sp->funcname, 
				 sp->so_in, sp->so_out,
				 sp->descr, sp->arg_in, sp->arg_out);
	InsertNode(&so->list_svc, MakeNodeFromObj(new_svc));
	sp++;
    }

    so->filename = _allocate_string(filename);

    return 1;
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
