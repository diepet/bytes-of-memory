#ifndef __lotto_h
#define __lotto_h

#include <rpc/rpc.h>

#define LOTTO_PROG_NUM (10000001)
#define LOTTO_VERS_NUM 1

#define LOTTO_LEGGI_RUOTA 3
#define LOTTO_LEGGI_TUTTO 4
#define LOTTO_NUOVA_ESTRAZIONE 5

#define MAXNAME 32
#define NUM_RUOTA 5
#define RUOTA_NULL "null"
#define MAXPASSWD 8

typedef struct _ruota {
    int numeri[NUM_RUOTA];
    char nome[MAXNAME]; 
} ruota;

typedef struct _lista_ruote {
    ruota *l_ruote;
    int size;
} lista_ruote;

void CreaListaRuote(ruota *estrazioni, lista_ruote *list);
void StampaRuota(ruota *r);
void StampaListaRuote(lista_ruote *lr);

int xdr_nomeruota(XDR *x, char *np);
int xdr_ruota(XDR *x, ruota *rp);
int xdr_lista_ruote_out(XDR *x, lista_ruote *lp);
int xdr_lista_ruote_in(XDR *x, lista_ruote *lp);

#endif
