#ifndef _UNIVERSAL_RPC
#define _UNIVERSAL_RPC
#include <stdio.h>
#include <rpc/rpc.h>
#include <math.h>


typedef struct _serv{
        char descr[50];
        unsigned long numero;
        char input[50];
        char output[50];
} servizio;

typedef struct _listaserv{
	int number;
	servizio *lista;
} listaserv;

int xdr_listaserv(XDR *, listaserv *);

#define LISTA_SERVIZI  ((u_long) 111)

#endif //_UNIVERSAL_RPC

