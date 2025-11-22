#include "counter.h"

static due_contatori contatore = {(long) 0, (long) 0, (long) 0};

main()
{

	SVCXPRT *transp;
	

	transp = svctcp_create(RPC_ANYSOCK, 0 , 0);
	
	if (transp == NULL){
		fprintf(stderr,"Non posso creare il servizio\n");
		exit(-1);
	}

	pmap_unset(RUSERPROG, RUSERVERS);
	
	if (!svc_register(transp, RUSERPROG, RUSERVERS,
		(void *) gestisci_contatori, IPPROTO_TCP)){
			fprintf(stderr,
			"Non posso registrare il servizio\n");
		exit (1);
	}

	svc_run();
	
}

gestisci_contatori(struct svc_req *req, SVCXPRT *transp)
{


	switch (req->rq_proc){

	case NULLPROC:
		if (!svc_sendreply(transp, (xdrproc_t) xdr_void, 0)){
			fprintf(stderr, "Errore in NULLPROC\n");
			return (1);
		}
		break;

	case MODIFY_COUNTERS:
	    {
		long modifiche[2];

		if (!svc_getargs(transp, (xdrproc_t) xdr_due_long, (char *) modifiche)){
			svcerr_decode(transp);
			return(2);
		}

		contatore.primo += modifiche[0];
		contatore.secondo += modifiche[1];
		contatore.accessi++;
		

		if (!svc_sendreply(transp, (xdrproc_t) xdr_due_contatori, (char *)&contatore)){
			fprintf(stderr, "Errore in MODIFY_COUNTERS\n");
			return (3);
		}
		
		return(1);
	   }

	case RESET_COUNTERS:
		contatore.primo = 0;
		contatore.secondo = 0;
		contatore.accessi++;
		

		if (!svc_sendreply(transp, (xdrproc_t) xdr_due_contatori, (char *)&contatore)){
			fprintf(stderr, "Errore in RESET_COUNTERS\n");
			return (4);
		}
		
		return(1);

	case ACCESS_COUNT:
		if (!svc_sendreply(transp, (xdrproc_t) xdr_u_long, 
			(char *) &contatore.accessi)){
			fprintf(stderr, "Errore in ACCESS_COUNT\n");
			return (5); 
		} 
		return(1);

	default:
		fprintf(stderr, "Procedura sconosciuta\n");
		return 6;
	}
}
