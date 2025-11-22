#include <stdio.h>
#include <rpc/rpc.h>
#include "vect_int.h"

static int *p = NULL;

int dispatch(struct svc_req *req, SVCXPRT *transp);

static int _get_len_vect_int(int *vp);

int main(void)
{
    SVCXPRT *transp;

    pmap_unset(LOTTO_PROG_NUM, LOTTO_VERS_NUM);

    if(!(transp = svctcp_create(RPC_ANYSOCK, 0, 0))) {
	fprintf(stderr, "errore creazione servizio RPC\n");
	exit(1);
    }

    if(!svc_register(transp, LOTTO_PROG_NUM, LOTTO_VERS_NUM,
		     (void *) dispatch, IPPROTO_TCP)) {
	fprintf(stderr, "errore registrazione servizio RPC\n");
	exit(1);
    }

    svc_run();
    fprintf(stderr, "errore esecuzione del servizio\n");
}

int dispatch(struct svc_req *req, SVCXPRT *transp)
{
    switch(req->rq_proc) {
	case LOTTO_LEGGI_RUOTA:
	{
	    char rname[MAXNAME];
	    ruota r;

	    if(!svc_getargs(transp, (xdrproc_t) xdr_nomeruota, 
			    (char *) &rname)) {
		fprintf(stderr, "errore lettura argomenti");
		return 2;
	    }
#ifdef DEBUG
	    printf("Server:Ho ricevuto %s\n", rname);
#endif
	    CercaRuota(estrazioni, rname, &r);
#ifdef DEBUG
	    printf("Server:Ruota trovata -> ");
	    StampaRuota(&r);
#endif
	    if(!svc_sendreply(transp, (xdrproc_t) xdr_ruota, (char *) &r)) {
		fprintf(stderr, "errore risposta al client");
		return 2;		
	    }
	    break;
	}
	case LOTTO_LEGGI_TUTTO:
	{
	    lista_ruote lr;

	    CreaListaRuote(estrazioni, &lr);
#ifdef DEBUG
	    StampaListaRuote(&lr);
#endif
	    if(!svc_sendreply(transp, (xdrproc_t) xdr_lista_ruote_out, (char *) &lr)) {
		fprintf(stderr, "errore risposta al client");
		return 2;		
	    }
/*
	    free(lr.l_ruote);
#ifdef DEBUG
	    printf("Memoria liberata!\n");
#endif
*/
	    break;
	}
	case LOTTO_NUOVA_ESTRAZIONE:
	{

	    break;
	}
    }
    return 1;
}

static int _get_len_vect_int(int *vp)
{
  int i;

  for(i=0; vp[i] != -1; i++);

  return i;
}
