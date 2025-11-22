//strutture dati per il server ed il client
#include <stdio.h>
#include <rpc/rpc.h>

#define PRENOTPROG ((u_long) 1000002)
#define PRENOTVER ((u_long) 1)

#define NUOVADATA ((u_long) 1)
//input per il servizio
typedef struct _NuovaDataIn {
	char data[15];
	int disponibilita;
	char password[15];
} NuovaDataIn;
//filtro per l'input
int xdr_NuovaDataIn(XDR *, NuovaDataIn *);
//dichiarazione della procedura che implementa il servizio
char * NuovaDataProc(NuovaDataIn *);

#define DISPONIBILI ((u_long) 2)
char * DisponibiliProc(char *);
int xdr_Stringa(XDR *, char *);

#define CERCA ((u_long) 3)
typedef struct _CercaIn {
	char nome[15];
	char cognome[15];
} CercaIn;
int xdr_CercaIn(XDR *, CercaIn *);
char * CercaProc(CercaIn *);

#define PRENOTAZIONE ((u_long) 4)
typedef struct _PrenotazioneIn {
	char data[15];
	char nome[15];
	char cognome[15];
	char matricola[15];
} PrenotazioneIn;
int xdr_PrenotazioneIn(XDR *, PrenotazioneIn *);
char * PrenotazioneProc(PrenotazioneIn *);

#define LISTA ((u_long) 5)
void ListaProc(void);

