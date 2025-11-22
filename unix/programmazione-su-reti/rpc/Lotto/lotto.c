#include "lotto.h"

void CreaListaRuote(ruota *estrazioni, lista_ruote *list)
{
    int i;

    list->l_ruote = estrazioni;
    for(i=0; strcmp(RUOTA_NULL, estrazioni[i].nome) != 0; i++);
    list->size = i;
}

void StampaRuota(ruota *r)
{
    printf("%s: %d %d %d %d %d\n", 
	   r->nome, 
	   r->numeri[0],
	   r->numeri[1],
	   r->numeri[2],
	   r->numeri[3],
	   r->numeri[4]);
}

void StampaListaRuote(lista_ruote *lr)
{
    int i;
    for(i=0; i<lr->size; i++)
	StampaRuota(&lr->l_ruote[i]);
}
