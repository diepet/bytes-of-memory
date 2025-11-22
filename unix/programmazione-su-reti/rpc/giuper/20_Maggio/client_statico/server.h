#include <stdio.h>
#include <rpc/rpc.h>
#include <math.h>
#include "universal.h"



#define RUSERPROG ((u_long) 0x40000012)
#define RUSERVERS ((u_long) 1)

#define CONV_EURO_LIRE  	((u_long) 11)
#define CONV_LIRE_EURO    	((u_long) 12)
#define INVERTI_STRINGA 	((u_long) 13)
#define LUNGHEZZA_STRINGA 	((u_long) 14)


int servizi(struct svc_req *, SVCXPRT *);

extern xdrproc_t xdr_stringa;

#ifdef DEBUG
	#define dprintf(x,y) fprintf(stderr,x,y)
#else
	#define dprintf(x,y)  
#endif
