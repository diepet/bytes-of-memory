#include <malloc.h>
#include <dlfcn.h>
#include <stdio.h>
#include "client.h"

tipo *
mktipofromshared(char *tipo_desc)
{       
	void *handle;
	char * error;
	char sharedname[40];
	tipo *result;

	result = (tipo *)malloc(sizeof(tipo));

	sprintf(sharedname,"./d_%s.so",tipo_desc);
 	handle = dlopen (sharedname, RTLD_LAZY);
 	if (!handle) {
	   fprintf(stderr, "Cannot open shared lib %s for input type\n",
					sharedname);
           fputs (dlerror(), stderr);
           exit(1);
  	}

  	result->filtro = dlsym(handle, "filtro");
  	if ((error = dlerror()) != NULL)  {
         	fprintf (stderr, "Filtro %s\n", error);
		free(result);
		return (tipo *) NULL;
   	}

  	result->new = dlsym(handle, "new");
  	if ((error = dlerror()) != NULL)  {
         	fprintf (stderr, "New %s\n", error);
		free(result);
		return (tipo *) NULL;
   	}

  	result->stampa = dlsym(handle, "stampa");
  	if ((error = dlerror()) != NULL)  {
         	fprintf (stderr, "stampa %s\n", error);
		free(result);
		return (tipo *) NULL;
   	}

  	result->scan = dlsym(handle, "scan");
  	if ((error = dlerror()) != NULL)  {
         	fprintf (stderr, "scan %s\n", error);
		free(result);
		return (tipo *) NULL;
   	}
	
	return result;
}
