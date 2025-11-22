#include <stdio.h>
#include <rpc/rpc.h>
#include "lotto.h"

static ruota estrazioni[] = {
    3, 4, 5, 8, 9, "bari",
    4, 2, 1, 0, 0 , "milano",
    5, 2, 4, 8, 25 , "napoli",
    0, 56, 0, 0, 0 , "palermo",
    0, 0, 0, 0, 0 , "roma",
    -1, -1, -1, -1, -1, RUOTA_NULL
};

static char password[MAXPASSWD] = "pippa";

int dispatch(struct svc_req *req, SVCXPRT *transp);
void CercaRuota(ruota *ruote, char *rname, ruota *res);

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
	    printf("Memoria liberata!\n");;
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

void CercaRuota(ruota *ruote, char *rname, ruota *res)
{
    int i, j;

    for(i=0; strcmp(ruote[i].nome, RUOTA_NULL) != 0; i++)
	if(strcmp(ruote[i].nome, rname) == 0) {
	    strcpy(res->nome, ruote[i].nome);
	    for(j=0; j<NUM_RUOTA; j++) res->numeri[j] = ruote[i].numeri[j];
	    return;
	}
    strcpy(res->nome, RUOTA_NULL);
    for(j=0; j<NUM_RUOTA; j++) res->numeri[j] = -1;    
}



