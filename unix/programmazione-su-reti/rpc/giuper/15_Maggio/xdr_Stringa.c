#include "ds.h"

int
xdr_Stringa(XDR *xdrsp, char *Req){

	return xdr_vector(xdrsp, Req, 15, sizeof(char), 
					    (xdrproc_t) xdr_char);
}
