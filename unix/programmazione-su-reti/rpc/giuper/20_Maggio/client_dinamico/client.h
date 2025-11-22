#include <stdio.h>
#include <rpc/rpc.h>
#include <math.h>
#include "universal.h"


#define RUSERPROG ((u_long) 0x40000012)
#define RUSERVERS ((u_long) 1)

#define CONV_EURO_LIRE  ((u_long) 11)
#define CONV_LIRE_EURO    ((u_long) 12)
#define INVERTI_STRINGA ((u_long) 13)
#define LUNGHEZZA_STRINGA ((u_long) 14)

typedef struct _tipo{
     char *(*new)(void);
     int (*stampa)(FILE *, char *);
     int (*scan)(FILE *, char *);
    xdrproc_t filtro; 
} tipo;


extern xdrproc_t xdr_stringa;

