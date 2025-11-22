#include "server.h"

static servizio lista[]={
		{"Convertitore Euro/Lire", 11, "double", "long"}, 
             	{"Convertitore Lire/Euro", 12, "long", "double"},
             	{"", 0 , "", ""}
};

static listaserv mialista ={
		sizeof(lista)/sizeof(servizio), 
		lista
};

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
        int i;

        switch (req->rq_proc){

        case NULLPROC:
                if (!svc_sendreply(transp, (xdrproc_t) xdr_void, 0)){
                        fprintf(stderr, "Errore in NULLPROC\n");
                        return (1);
                }
                break;

        case LISTA_SERVIZI:
            {
            
	    dprintf("Procedura Lista Servizi: %d\n", LISTA_SERVIZI);
            if (!svc_sendreply(transp, (xdrproc_t) xdr_listaserv, 
						(char *)&mialista)){
                        fprintf(stderr, "Errore in LISTA_SERVIZI\n");
                        return (3);

                }
	        return(1);
            }        

        case CONV_EURO_LIRE:  
            {
                double euro;
                long lire;

	    	dprintf("Procedura Euro-->Lire: %d\n", CONV_EURO_LIRE);
                if (!svc_getargs(transp, (xdrproc_t) xdr_double, (char *) &euro)){
                        svcerr_decode(transp);
                        return(2);
                }

	       dprintf("Input: %f\n",euro);

               lire = 1936.27 * euro;
	       dprintf("Output: %ld\n",lire);
                
                if (!svc_sendreply(transp, (xdrproc_t) xdr_long, (char *)&lire)){
                        fprintf(stderr, "Errore in CONVERTITORE EURO/LIRE\n");
                        return (3);
                }
                
                return(1);
           }

       case CONV_LIRE_EURO:
            {
                long  lire;
                double euro;

	    	dprintf("Procedura Lire-->Euro: %d\n", CONV_LIRE_EURO);

                if (!svc_getargs(transp, (xdrproc_t) xdr_long, (char *) &lire)){
                        svcerr_decode(transp);
                        return(2);
                }

                dprintf("input %d\n", lire);
                euro= lire/1936.27 ;
                dprintf("ris %f\n",euro);

                if (!svc_sendreply(transp, (xdrproc_t) xdr_double, (char *)&euro)){
                        fprintf(stderr, "Errore in CONVERTITORE LIRE/EURO\n");
                        return (3);
                }
                
                return(1);
           }

     
        default:
                fprintf(stderr, "Procedura sconosciuta\n");
                //return 6;
        }

}



