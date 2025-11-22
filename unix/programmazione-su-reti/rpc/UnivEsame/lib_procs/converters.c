#include "service_t.h"

char _my_description[] = "Money Converters";
bool_t _my_so_is_closable = 1;
service_t _my_services[] = {

    31, "euro_in_lire", "d_double.so", "d_long.so", 
    "Euro in lire", "double", "long",

    30, "lire_in_euro", "d_long.so", "d_double.so", 
    "Lire in euro", "long", "double",

    0, NULL, NULL, NULL, NULL, NULL, NULL    
};

char *euro_in_lire(char *euro)
{
    double e = *((double *) euro);
    long *l = (long *) malloc(sizeof(long));

    if(!l) {
	fprintf(stderr, "malloc error in euro_in_lire\n");
	exit(1);
    }
    
    *l = e * 1936.27;

    return (char *) l;
}

char *lire_in_euro(char *lire)
{
    long l = *((long *) lire);
    double *e = (double *) malloc(sizeof(double));

    if(!e) {
	fprintf(stderr, "malloc error in lire_in_euro\n");
	exit(1);
    }
    
    *e = (double) l / 1936.27;

    return (char *) e;
}

