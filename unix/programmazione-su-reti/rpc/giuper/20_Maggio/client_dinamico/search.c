#include "client.h"


servizio *
search_filters(listaserv lista, int serv)
{

	servizio *ptr;

	

        for(ptr=lista.lista; ptr->numero; ptr++)
		if (ptr->numero == serv)
			return ptr;

	return (servizio *)NULL;
}

