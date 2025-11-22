#include "lotto.h"

int xdr_nomeruota(XDR *x, char *np)
{
    if(!xdr_vector(x, np, MAXNAME, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;
    return 1;   
}

int xdr_ruota(XDR *x, ruota *rp)
{
    if(!xdr_vector(x, (char *) rp->numeri, NUM_RUOTA, sizeof(int),
		   (xdrproc_t) xdr_int))
	return 0;
    if(!xdr_vector(x, rp->nome, MAXNAME, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;
    return 1;
}

int xdr_lista_ruote_out(XDR *x, lista_ruote *lp)
{
    if(!xdr_int(x, &lp->size))
	return 0;
    if(!xdr_vector(x, (char *) lp->l_ruote, lp->size, sizeof(ruota),
		   (xdrproc_t) xdr_ruota))
	return 0;
    return 1;
}

int xdr_lista_ruote_in(XDR *x, lista_ruote *lp)
{
    if(!xdr_int(x, &lp->size))
	return 0;

    if((lp->l_ruote = (ruota *) malloc(sizeof(ruota) * lp->size)) == NULL) {
	fprintf(stderr, "malloc error\n");
	exit(-1);
    }
    if(!xdr_vector(x, (char *) lp->l_ruote, lp->size, sizeof(ruota),
		   (xdrproc_t) xdr_ruota))
	return 0;
    return 1;
}
