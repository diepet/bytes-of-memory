#include "banca.h"

void StampaUtente(utente *up)
{
    int i;

    printf("username:%s\n", up->username);
    printf("pin:%d\n", up->pin);
    printf("saldo:%f\n", up->saldo);
    printf("lunghezza cognome:%d\n", up->l_cognome);
    printf("cognme:%s\n", up->cognome);
    printf("lunghezza nome:%d\n", up->l_nome);
    printf("nome:%s\n", up->nome);
}

void destroyer_utente(void *up)
{
    utente *casted_up = up;
    free(casted_up->nome);
    free(casted_up->cognome);
    free(casted_up);
}

int xdr_utente(XDR *x, utente *up)
{
    if(!xdr_vector(x, up->username, USERNAME_CHARS + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_vector(x, up->pin, PIN_DIGITS + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_double(x, &up->saldo))
	return 0;

    if(!xdr_u_int(x, &up->l_cognome))
	return 0;

    if(!up->cognome) 
	if(!(up->cognome = (char *) malloc((up->l_cognome + 1) * sizeof(char)))) {
	    fprintf(stderr, "malloc error in xdr_utente\n");
	    exit(-1);
	}

    if(!xdr_vector(x, up->cognome, up->l_cognome + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_u_int(x, &up->l_nome))
	return 0;

    if(!up->nome) 
	if(!(up->nome = (char *) malloc((up->l_nome + 1) * sizeof(char)))) {
	    fprintf(stderr, "malloc error in xdr_utente\n");
	    exit(-1);
	}

    if(!xdr_vector(x, up->nome, up->l_nome + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    return 1;
}

int xdr_operazione(XDR *x, operazione *op)
{
    if(!xdr_vector(x, op->username, USERNAME_CHARS + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_vector(x, op->pin, PIN_DIGITS + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_double(x, &op->quantita))
	return 0;
}

int xdr_risposta(XDR *x, risposta *rp)
{
    if(!xdr_u_int(x, &rp->l_messaggio))
	return 0;

    if(!rp->messaggio) 
	if(!(rp->messaggio = (char *) malloc((rp->l_messaggio + 1) * sizeof(char)))) {
	    fprintf(stderr, "malloc error in xdr_utente\n");
	    exit(-1);
	}

    if(!xdr_vector(x, rp->messaggio, rp->l_messaggio + 1, sizeof(char),
		   (xdrproc_t) xdr_char))
	return 0;

    if(!xdr_utente(x, rp->user_info))
	return 0;
}
