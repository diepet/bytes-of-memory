#include "client.h"

extern tipi primitivi[];

void
search_filters(listaserv lista, int serv, tipi **tipo_i, tipi **tipo_o)
{

	char *input  = NULL; 
	char *output = NULL; 
	servizio *ptr;
	tipi *tptr;

	
	*tipo_i = (tipi *) NULL;
	*tipo_o = (tipi *) NULL;

        for(ptr=lista.lista; ptr->numero; ptr++){
		if (ptr->numero == serv){
			input  = ptr->input;
			output = ptr->output;
			break;
		}
        } 

	if (input == NULL)
		return;

	for(tptr=primitivi; tptr->filtro; tptr++){
		if(!strcmp(input, tptr->tipo))
			*tipo_i = tptr;
		if(!strcmp(output, tptr->tipo))
			*tipo_o = tptr;
	}
}

