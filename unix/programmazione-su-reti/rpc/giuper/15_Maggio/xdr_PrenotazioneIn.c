#include "ds.h"

int
xdr_PrenotazioneIn(XDR *xdrsp, PrenotazioneIn *Req){

	if (!xdr_vector(xdrsp, Req->data, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;

	if (!xdr_vector(xdrsp, Req->nome, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;

	if (!xdr_vector(xdrsp, Req->cognome, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;

	if (!xdr_vector(xdrsp, Req->matricola, 15, sizeof(char), 
					    (xdrproc_t) xdr_char))
		return 0;


	return 1;
}
