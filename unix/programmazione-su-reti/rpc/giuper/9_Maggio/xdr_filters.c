/* RPC 
	high level example
	double counter 		*/

#include <rpc/rpc.h>
#include "counter.h"

xdr_duechar(XDR *xdrsp, char *duechar)
{

	return (xdr_vector(xdrsp, duechar, 2, sizeof(char), (xdrproc_t) xdr_char));

}
	
	
xdr_duecounter(XDR *xdrsp, duecounter *contatori)
{

	if (!xdr_u_long(xdrsp, &contatori->primo))
		return 0;

	if (!xdr_u_long(xdrsp,&contatori->secondo))
		return 0;

	return 1;

}
