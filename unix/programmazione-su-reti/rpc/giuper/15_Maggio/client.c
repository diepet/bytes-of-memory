#include <stdio.h>
#include <rpc/rpc.h>
#include "ds.h"

main(int argc, char **argv)
{


	int stat;
	if (argc < 3){	
		fprintf(stderr,"Mancano dati\n");
		exit(-1);
	}

	
	if (argv[2][0] == 'n'){
		if (argc < 6) {
			fprintf(stderr,"usage: %s <address> n <data> <disponibilita> <password>\n", 
					argv[0]);
			exit(-1);
		}
		{
//client address n data disp password
// 0	  1      2  3    4     5
			NuovaDataIn *Req;
			int 	result;

			Req=(NuovaDataIn *)malloc(sizeof(NuovaDataIn));
			Req->disponibilita = atoi(argv[4]);
			strcpy(Req->data, argv[3]);
			strcpy(Req->password, argv[5]);

			stat=callrpc(argv[1], PRENOTPROG, PRENOTVER, 
				NUOVADATA, 
				(xdrproc_t) xdr_NuovaDataIn, (char *)Req,
				(xdrproc_t) xdr_int, (char *)&result);
	
			if (stat<0){
				clnt_perrno(stat);
				exit(1);
			}
			
			printf ("Risultato %d\n",result);
			exit(0);
		}
	}

//client address d data 
// 0	  1      2  3    
	if (argv[2][0] == 'd'){
		if (argc < 4) {
			fprintf(stderr,"usage: %s <address> d <data>\n",argv[0]);
			exit(-1);
		}

		{
		int result;
		stat=callrpc(argv[1], PRENOTPROG, PRENOTVER, 
			DISPONIBILI, 
			(xdrproc_t) xdr_Stringa, argv[3],
			(xdrproc_t) xdr_int, (char *)&result);
		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}
		
		if (result == -1){
			printf ("Data non trovata\n");
		} else {
			printf ("Disponibili %d\n",result);
		}
		exit(0);
		}

	}


//client address c nome cognome 
// 0	  1      2  3    4      
	if (argv[2][0] == 'c'){

		if (argc < 5) {
			fprintf(stderr,"usage: %s <address> c <nome> <cognome>\n",argv[0]);
			exit(-1);
		}

		{CercaIn Req;
		  char data[15];
		  strcpy(Req.nome,argv[3]);
		  strcpy(Req.cognome,argv[4]);
		  
		  stat=callrpc(argv[1], PRENOTPROG, PRENOTVER, 
			CERCA, 
			(xdrproc_t) xdr_CercaIn, (char *)&Req,
			(xdrproc_t) xdr_Stringa, data);

		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}

		if (!data){
			printf("Nessuna prenotazione trovata\n");
		}  else {
			printf ("Prenotazione trovata per %s\n",data);
		}

		exit(0);
		}
	}

//client address p nome cognome matricola data
// 0	  1      2  3    4       5         6
	if (argv[2][0] == 'p'){
		if (argc < 7) {
			fprintf(stderr,"usage: %s <address> p <nome> <cognome> <matricola> <data>\n",argv[0]);
			exit(-1);
		}

		{PrenotazioneIn Req;
		  int result;
		  strcpy(Req.nome,argv[3]);
		  strcpy(Req.cognome,argv[4]);
		  strcpy(Req.matricola,argv[5]);
		  strcpy(Req.data,argv[6]);
		  
		  stat=callrpc(argv[1], PRENOTPROG, PRENOTVER, 
			PRENOTAZIONE, 
			(xdrproc_t) xdr_PrenotazioneIn, (char *)&Req,
			(xdrproc_t) xdr_int, (char *)&result);

		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}

		if(result==-1)
			printf("Data non trovata\n");
		if(result==-2)
			printf("Non c'e' disponibilita'\n");
		if(result==0)
			printf("Prenotazione effettuata'\n");

		exit(0);
		}
	}


	if (argv[2][0] == 'l'){
		stat=callrpc(argv[1], PRENOTPROG, PRENOTVER, 
			LISTA, 
			(xdrproc_t) xdr_void, 0,
			(xdrproc_t) xdr_void, 0);
		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}
		exit(0);
			
	}
	
	printf("Ma che scrivi!\n");


}
