#include "ds.h"
#include "ds_server.h"

extern DataAttiva *DateCreate;

char *
PrenotazioneProc(PrenotazioneIn *Req){

	int *res;
	DataAttiva *ptr;
	Prenotazione *NuovaPrenotazione;
	
	res = (int *)malloc(sizeof(int));

#ifdef DEBUG
	printf("Data richiesta %s\n", Req->data);
	printf("Nome richiesta %s\n", Req->nome);
	printf("Cognome richiesta %s\n", Req->cognome);
	printf("Matricola richiesta %s\n", Req->matricola);
#endif

//mi preparo al peggio
	*res = -1;
//cerco la data richiesta
	for(ptr=DateCreate;ptr;ptr=ptr->next){
		if (!strcmp(ptr->data,Req->data))
			break;
	}

//non ho trovato la data
	if (!ptr)
		return((char *) res);
		
	*res = -2;
//non c'e' disponibilita'
	if (ptr->disponibilita==0)
		return((char *) res);



//c'e' disponibilita'
	ptr->disponibilita--;
	NuovaPrenotazione= (Prenotazione *)malloc(sizeof(Prenotazione));
	strcpy(NuovaPrenotazione->nome,Req->nome);
	strcpy(NuovaPrenotazione->cognome,Req->cognome);
	strcpy(NuovaPrenotazione->matricola,Req->matricola);
	NuovaPrenotazione->next = ptr->prenotazione;
	ptr->prenotazione=NuovaPrenotazione;

	*res = 0;
	return ((char *)res);
}
	



