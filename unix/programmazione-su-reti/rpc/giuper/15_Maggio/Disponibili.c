#include "ds.h"
#include "ds_server.h"

extern DataAttiva *DateCreate;

char *
DisponibiliProc(char *Data){

	int *res;
	DataAttiva *ptr;
	
	res = (int *)malloc(sizeof(int));

#ifdef DEBUG
	printf("Data richiesta %s\n", Data);
#endif

	*res = -1;

	for(ptr = DateCreate; ptr; ptr = ptr->next){
		if (!strcmp(Data,ptr->data)){
			*res = ptr->disponibilita;
			return ((char *)res);
		}
	}

	return ((char *)res);
}
	



