#include <stdio.h>
#include <rpc/rpc.h>

typedef struct _duecont{
	long primo;
	long secondo;
	unsigned long accessi;
} due_contatori;


#define RUSERPROG ((u_long) 0x40000007)
#define RUSERVERS ((u_long) 1)

#define MODIFY_COUNTERS ((u_long) 3)
#define RESET_COUNTERS  ((u_long) 4)
#define ACCESS_COUNT    ((u_long) 5)

int gestisci_contatori(struct svc_req *, SVCXPRT *);
int xdr_due_contatori(XDR *, due_contatori  *);
int xdr_due_long(XDR *, long  *);

