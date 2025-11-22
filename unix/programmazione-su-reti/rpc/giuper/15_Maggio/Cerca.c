#include "ds.h"
#include "ds_server.h"

extern DataAttiva *DateCreate;

char *
CercaProc(CercaIn *Req){

	DataAttiva *pdata;
	Prenotazione *pprenot;
	

#ifdef DEBUG
	printf("Nome richiesta %s\n", Req->nome);
	printf("Cognome richiesta %s\n", Req->cognome);
#endif

//scorro la lista delle date
	for(pdata = DateCreate; pdata; pdata = pdata->next){
//per ogni data scorro la lista delle prenotazioni per quella data
		for(pprenot=pdata->prenotazione; pprenot; pprenot = pprenot->next){
			if ((!strcmp(Req->nome,pprenot->nome)) &&
			    (!strcmp(Req->cognome,pprenot->cognome))){
					return ((char *)pdata->data);
			}
		}
	}

//non ho trovato nessuna prenotazione
	return ((char *)NULL);
}
