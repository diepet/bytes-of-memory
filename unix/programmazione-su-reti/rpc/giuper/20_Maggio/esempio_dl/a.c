#include <stdio.h>
#include <dlfcn.h>

int main(int argc, char **argv) {
           void *handle;
           int (*func)(int);
           char *error;
	   int *x;

           handle = dlopen ("./b.so", RTLD_LAZY);
           if (!handle) {
                    fputs (dlerror(), stderr);
                    exit(1);
             }

            func = dlsym(handle, "raddoppia");
            if ((error = dlerror()) != NULL)  {
                    fprintf (stderr, "%s\n", error);
                    exit(1);
            }

	    x = dlsym(handle, "x");
	
	    printf("x=%d\n", *x);

            printf ("%d\n", (*func)(40));
            dlclose(handle);
}

