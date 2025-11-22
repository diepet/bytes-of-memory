#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include "universal.h"
#include "service.h"
#include "list.h"
#include "univ_cli_ser.h"

service *SearchService(list *listsvc, u_long n_svc)
{
    service *ptr;

    for_each_obj_in_list(ptr, *listsvc) 
	if(ptr->number == n_svc) break;
    
    return ptr;
}

so_type *MakeSharedObjectType(char *path_so, char *file_so)
{
    void *handle;
    char *error;
    so_type *result;
    char so[MAXNAME];

    if(!(result = (so_type *) malloc(sizeof(so_type)))) {
	fprintf(stderr, "malloc error in make_so_type\n");
	exit(1);
    }
    
    strcpy(so, path_so);
    strcat(so, file_so);

    handle = dlopen(so, RTLD_LAZY);
    if (!handle) {
	fprintf(stderr, "Cannot open shared library %s for input type\n",
		file_so);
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

int CheckFileSO(char *path_so, char *file_so)
{
    char so[MAXNAME];

    strcpy(so, path_so);
    strcat(so, file_so);

    return !access(so, F_OK);
}

void GetFile(char *path_so, char *file_so,  file_t *out)
{
    char so[MAXNAME];
    int fd;

    strcpy(so, path_so);
    strcat(so, file_so);

    if((fd = open(so, O_RDONLY)) == -1) {
	out->size = 0;
	out->content = (char *) malloc(sizeof(char));
	out->content[0] = '\0';
    } else {
	lseek(fd, 0, SEEK_END);
	out->size = lseek(fd, 0, SEEK_CUR);
	lseek(fd, 0, SEEK_SET);
	if(!(out->content = malloc(out->size * sizeof(char)))) {
	    fprintf(stderr, "malloc error in GetFile\n");
	    exit(1);
	}
	if(read(fd, out->content, out->size) != out->size) {
	    fprintf(stderr, "read error in GetFile\n");
	    exit(1);
	}
	close(fd);
    }
}
