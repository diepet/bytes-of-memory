#include "server.h"

static servizio lista[]={
		{"Raddoppia un double",    18, "double", "double"}, 
		{"Convertitore Euro/Lire", 11, "double", "long"}, 
             	{"Convertitore Lire/Euro", 12, "long",   "double"},
             	{"", 0 , "", ""}
};

static listaserv mialista={ 
		sizeof(lista)/sizeof(servizio), lista};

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
                (void *) servizi, IPPROTO_TCP)){
                        fprintf(stderr,
                        "Non posso registrare il servizio\n");
                exit (1);
        }

        svc_run();
        
}

int
servizi(struct svc_req *req, SVCXPRT *transp)
{

        switch (req->rq_proc){

        case NULLPROC:
                if (!svc_sendreply(transp, (xdrproc_t) xdr_void, 0)){
                        fprintf(stderr, "Errore in NULLPROC\n");
                        return (1);
                }
                break;

        case LISTA_SERVIZI:
            {
	    	fprintf(stderr, "Procedura Lista n. %d\n", LISTA_SERVIZI);
            	if (!svc_sendreply(transp, 
			(xdrproc_t) xdr_listaserv, (char *)&mialista)){
                        fprintf(stderr, "Errore in LISTA_SERVIZI\n");
                        return (3);
                }
	        return(1);
            }        

        case 18: // Raddoppia
            {
               double oper, risultato;

	       printf("Procedura Raddoppia n. %d\n", 18);
               if (!svc_getargs(transp, (xdrproc_t) xdr_double, 
				(char *) &oper)){
                        svcerr_decode(transp);
                        return(2);
               }
	       printf("\tInput: %f\n", oper);
               risultato = 2*oper;
	       printf("\tOutput: %f\n", risultato);
                
               if (!svc_sendreply(transp, (xdrproc_t) xdr_double, 
						(char *)&risultato)){
                        fprintf(stderr, "Errore in ECHO\n");
                        return (3);
               }
                
               return(7);
           }

        case 11: /*CONVERTITORE EURO/LIRE*/
            {
               double oper;
               long risultato;

	       printf("Procedura Euro-->Lire n. %d\n", 11);
               if (!svc_getargs(transp, (xdrproc_t) xdr_double, 
			(char *) &oper)){
                        svcerr_decode(transp);
                        return(2);
                }

	       printf("\tInput: %f\n", oper);
               risultato=(long)1936.27*oper;
	       printf("\tOutput: %ld\n", risultato);
                
                if (!svc_sendreply(transp, (xdrproc_t) xdr_long, 
					(char *)&risultato)){
                        fprintf(stderr, "Errore in CONVERTITORE EURO/LIRE\n");
                        return (3);
                }
                
                return(1);
           }

       	case 12: /*CONVERTITORE LIRE/EURO*/
            {
               long modifiche;
               double risultato;

	       printf("Procedura Lire-->Euro n. %d\n", 12);

               if (!svc_getargs(transp, (xdrproc_t) xdr_long, 
					(char *) &modifiche)){
                    svcerr_decode(transp);
                    return(2);
               }

               printf("\tinput %d\n",modifiche);
               risultato=(modifiche/1936.27);
               printf("\tris %f\n",risultato);

               if (!svc_sendreply(transp, (xdrproc_t) xdr_double, 
					(char *)&risultato)){
                       fprintf(stderr, "Errore in CONVERTITORE LIRE/EURO\n");
                       return (3);
               }
                
               return(1);
           }

        default:
                fprintf(stderr, "Procedura sconosciuta\n");
		return(1);
        }
	

}


