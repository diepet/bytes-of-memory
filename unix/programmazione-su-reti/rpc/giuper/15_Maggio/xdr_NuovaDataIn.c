#include "ds.h"

int
xdr_NuovaDataIn(XDR *xdrsp, NuovaDataIn *Req){

	if (!xdr_vector(xdrsp, Req->data, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;

	if (!xdr_int(xdrsp, &Req->disponibilita))
		return 0;

	if (!xdr_vector(xdrsp, Req->password, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;

	return 1;
}
