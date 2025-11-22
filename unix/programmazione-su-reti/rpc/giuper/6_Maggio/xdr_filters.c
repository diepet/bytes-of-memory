#include "counter.h"

int
xdr_due_long(XDR *x, long *arr)
{
	return(xdr_vector(x, (char *)arr, 2, sizeof(long), 
			(xdrproc_t) xdr_long));

}

int
xdr_due_contatori(XDR *x, due_contatori *counters)
{

	if (!xdr_long(x, &counters->primo))
		return 0;

	if (!xdr_long(x, &counters->secondo))
		return 0;

	if (!xdr_u_long(x, &counters->accessi))
		return 0;

}
