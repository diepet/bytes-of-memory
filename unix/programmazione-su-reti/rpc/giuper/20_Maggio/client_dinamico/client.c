#include <rpc/rpc.h>
#include <sys/socket.h>
#include <time.h>
#include <netdb.h>
#include <dlfcn.h> //per dlopen
#include <stdio.h>

#include "client.h"


extern servizio *search_filters(listaserv, int);
extern tipo *mktipofromshared(char *);
void print_services(listaserv);

main(int argc, char **argv)
{

        struct hostent *hp;
        CLIENT *client;
        struct sockaddr_in server;
        int sock = RPC_ANYSOCK;
        int serv;
        struct timeval pertry_timeout;
        enum clnt_stat clnt_stat;

        listaserv lista;

	char *servname = "localhost";
	servizio *chosen;

	tipo *tipo_input, *tipo_output;
	char *ptr_in, *ptr_out;


        if (argc >= 2) {
		servname = argv[1];
        }

         if((hp = gethostbyname(servname)) == NULL) {
                fprintf(stderr, "Ma chi sarebbe questo %s\n", servname);
                exit(-1);
        }

        bcopy(hp->h_addr, &server.sin_addr, hp->h_length);
        server.sin_family = AF_INET;
        server.sin_port = 0;

        if ((client = clnttcp_create(&server, RUSERPROG, RUSERVERS,
                &sock, 0, 0)) == NULL){
                clnt_pcreateerror("Error in clnttcp_create");
                exit(-1);
        }
       
        pertry_timeout.tv_sec = 20;
        pertry_timeout.tv_usec = 0;
        
	lista.number = 0;
	lista.lista = malloc(8*sizeof(servizio));
        clnt_stat = clnt_call(
                client,
		LISTA_SERVIZI,
                (xdrproc_t) xdr_void, 0,
                (xdrproc_t) xdr_listaserv,(char *)&lista,
                pertry_timeout
        );

	print_services(lista);
        printf("Scegli un servizio (numero) : ");
	scanf("%d", &serv);
	chosen = search_filters(lista, serv);
	

	tipo_input  = mktipofromshared(chosen->input);
	tipo_output = mktipofromshared(chosen->output);


        printf("inserisci input ");
	ptr_in = (*(tipo_input->new))();
        (*(tipo_input->scan))(stdin, ptr_in);
	printf("input: "); 
	(*(tipo_input->stampa))(stdout, ptr_in); 
	printf("\n");

	ptr_out = (*(tipo_output->new))();

        clnt_stat = clnt_call(
                    client, serv,
                     tipo_input->filtro,  ptr_in,
                     tipo_output->filtro, ptr_out,
                    pertry_timeout
        );
        if (clnt_stat != RPC_SUCCESS) {
            clnt_perror(client, "rpc");
            exit(-1);
        }

	printf("output: "); 
	(*(tipo_output->stampa))(stdout, ptr_out); 
	printf("\n");

}
       




void
print_services(listaserv lista)
{

	servizio *ptr;
        for(ptr=lista.lista; ptr->numero; ptr++){
          printf("Descrizione : %s\n",     ptr->descr);
          printf("\tNumero      : %d\n",   ptr->numero);
          printf("\tTipo input  : %s\n",   ptr->input);
          printf("\tTipo output : %s\n\n", ptr->output);
        } 

}



