#include "ds.h"
#include "ds_server.h"

extern DataAttiva *DateCreate;
extern char PasswordGestore[];

static int _CercaData(char *);

char *
NuovaDataProc(NuovaDataIn *Req){

	DataAttiva *NuovaData; 
	int *res;

	res = (int *)malloc(sizeof(int));

#ifdef DEBUG
	fprintf(stderr, "Data richiesta %s\n", Req->data);
	fprintf(stderr, "Disponibilita' richiesta %d\n", Req->disponibilita);
	fprintf(stderr, "Password richiesta %s\n", Req->password);
	fprintf(stderr, "Password Gestore %s\n",  PasswordGestore);
#endif

	if (strcmp(PasswordGestore, Req->password)){
		*res=1;
		return((char *) res);
	}

	if (_CercaData(Req->data)){
#ifdef DEBUG
	fprintf(stderr, "Data gia' creata\n");
#endif
		*res=0;
		return ((char *)res);
	}
		

	NuovaData = (DataAttiva *)malloc(sizeof(DataAttiva));

	strcpy(NuovaData->data, Req->data);
	NuovaData->disponibilita = Req->disponibilita;
	NuovaData->next = DateCreate;
	NuovaData->prenotazione = NULL;
	DateCreate = NuovaData;
	
	*res=0;
	return ((char *)res);
}

//se la data esiste restituisce 1
//se la data non esiste restituisce 0
int 
_CercaData(char *data)
{
	DataAttiva *tmp; 
	
	for(tmp=DateCreate; tmp; tmp=tmp->next)
		if (!strcmp(data, tmp->data))
			return 1;
	return 0;
}
