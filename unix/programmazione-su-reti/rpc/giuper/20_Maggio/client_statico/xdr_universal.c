#include "universal.h"

int
xdr_stringa(XDR *x, char *arr)
{
        return(xdr_vector(x, (char *)arr, 50, sizeof(char), 
                        (xdrproc_t) xdr_char));

}


int
xdr_servizio(XDR *x, servizio *parametri)
{

        
        if (!xdr_stringa(x, parametri->descr))
                return 0;

        if (!xdr_stringa(x, parametri->input))
                return 0;
 
        if (!xdr_stringa(x, parametri->output))
                return 0;

        if (!xdr_long(x, &parametri->numero))
                return 0;

	return 1;
}

int
xdr_listaserv(XDR *x, listaserv *lista)
{

	if (!xdr_int(x, &lista->number))
		return 0;

        return(xdr_vector(x, (char *)lista->lista, lista->number, 
				sizeof(servizio), (xdrproc_t) xdr_servizio));

}

