#include "ds.h"
#include "ds_server.h"

extern DataAttiva *DateCreate;

void
ListaProc(){

	DataAttiva *ptr=DateCreate;

	for(;ptr;ptr=ptr->next)
		fprintf(stderr,"Data: %s\n\tDisp:%d\n", ptr->data, ptr->disponibilita);
	return;
}


