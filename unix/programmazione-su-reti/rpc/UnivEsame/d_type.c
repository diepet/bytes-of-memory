#include <dlfcn.h>
#include "d_type.h"

d_type *MakeDynamicType(char *path_so, char *file_so)
{
    void *handle;
    char *error;
    d_type *result;
    char so[MAXDTYPENAME];

    if(!(result = (d_type *) malloc(sizeof(d_type)))) {
	fprintf(stderr, "malloc error in make_so_type\n");
	exit(1);
    }
    
    sprintf(so, "%s%s", path_so, file_so);

    handle = dlopen(so, RTLD_LAZY);
    if (!handle) {
	fprintf(stderr, "Cannot open shared object %s\n",file_so);
	fputs(dlerror(), stderr);
	exit(1);
    }
    
    result->handle = handle;

    result->new = dlsym(handle, "new");
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "new %s\n", error);
	exit(1);
    }
    
    result->print = dlsym(handle, "print");
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "print %s\n", error);
	exit(1);
    }
    
    result->scan = dlsym(handle, "scan");
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "scan %s\n", error);
	exit(1);
    }

    result->destroy = dlsym(handle, "destroy");
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "destroy %s\n", error);
	exit(1);
    }
    
    result->filter = dlsym(handle, "filter");
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "filter %s\n", error);
	exit(1);
    }
    
    return result;
}
