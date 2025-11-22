#include "ds.h"
#include "ds_server.h"

char PasswordGestore[]="UltimaProva";
DataAttiva *DateCreate=NULL; //lista delle date attive


main(int argc, char **argv){

	int res;

	res = registerrpc(PRENOTPROG, PRENOTVER, NUOVADATA,
			NuovaDataProc, xdr_NuovaDataIn, xdr_int);

	res =  registerrpc(PRENOTPROG, PRENOTVER, LISTA,
			ListaProc, xdr_void, xdr_void);

	res =  registerrpc(PRENOTPROG, PRENOTVER, DISPONIBILI,
			DisponibiliProc, xdr_Stringa, xdr_int);

	res =  registerrpc(PRENOTPROG, PRENOTVER, PRENOTAZIONE,
			PrenotazioneProc, xdr_PrenotazioneIn, xdr_int);

	res =  registerrpc(PRENOTPROG, PRENOTVER, CERCA,
			CercaProc, xdr_CercaIn, xdr_Stringa);



	svc_run();
	fprintf(stderr, "svc_run ha terminato la sua esecuzione\n");
	exit(1);
}
