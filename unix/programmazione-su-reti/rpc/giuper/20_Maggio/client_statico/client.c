#include <rpc/rpc.h>
#include <sys/socket.h>
#include <time.h>
#include <netdb.h>

#include "client.h"

tipi primitivi[]={
//                                         s       p
       {"int",     (xdrproc_t)xdr_int,    "%d",  "%d",  sizeof(int)},
       {"long",    (xdrproc_t)xdr_long,   "%ld", "%ld", sizeof(long)},
       {"char",    (xdrproc_t)xdr_char,   "%c",  "%c",  sizeof(char)},
       {"double",  (xdrproc_t)xdr_double, "%lf", "%f",  sizeof(double)},
       {"float",   (xdrproc_t)xdr_float,  "%f",  "%f",  sizeof(float)},
       {"", (xdrproc_t)NULL , ""}
};

extern search_filters(listaserv, int, tipi **, tipi **);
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
        long double ptr_in, ptr_out;
        xdrproc_t filtro_in,filtro_out;

	tipi *tipo_input, *tipo_output;
	char *servname = "localhost";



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
                 
	
	search_filters(lista, serv, &tipo_input, &tipo_output);
	if (tipo_input == (tipi *)NULL){
		fprintf(stderr, "Non ho trovato il filtro di input\n");
		exit(-1);
	}
	if (tipo_output == (tipi *)NULL){
		fprintf(stderr, "Non ho trovato il filtro di output\n");
		exit(-1);
	}

	filtro_in  = tipo_input->filtro;
	filtro_out = tipo_output->filtro;

	printf("Input tipo %s sf %s pf %s len %d\n",
		tipo_input->tipo,
		tipo_input->sf,
		tipo_input->pf,
		tipo_input->len);

	printf("Output tipo %s sf %s pf %s len %d\n",
		tipo_output->tipo,
		tipo_output->sf,
		tipo_output->pf,
		tipo_output->len);


        printf("inserisci input ");
        scanf(tipo_input->sf, &ptr_in);
	printf("input: "); printf(tipo_input->pf, ptr_in); printf("\n");


        clnt_stat = clnt_call(
                    client,
                    serv,
                    (xdrproc_t) filtro_in, (char *)&ptr_in,
                    (xdrproc_t) filtro_out, (char *)&ptr_out,
                    pertry_timeout
        );
        if (clnt_stat != RPC_SUCCESS) {
            clnt_perror(client, "rpc");
            exit(-1);
        }

	printf("output: "); 
	printf(tipo_output->pf, ptr_out); printf("\n");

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
