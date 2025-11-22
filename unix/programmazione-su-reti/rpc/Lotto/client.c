#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <rpc/rpc.h>
#include "lotto.h"

static const char *usage = "Usage:%s <server address> [r nome_ruota|a|w]";

CLIENT *ConnettiClientRPC(char *server_name, u_long prognum, u_long versnum);

int main(int argc, char *argv[])
{
    CLIENT *transp;
    enum clnt_stat call_state;
    struct timeval tout = { 20, 20 };

    if(argc < 3) {
	printf(usage, argv[0]);
	exit(0);
    }

    if(argv[2][0] == 'r' && argc == 4) {
	//argv[0]  <server address>  r  <nome ruota>
	//   0            1          2       3
	ruota res;

	transp = ConnettiClientRPC(argv[1], LOTTO_PROG_NUM, LOTTO_VERS_NUM);

	if((call_state = clnt_call(transp, LOTTO_LEGGI_RUOTA,
				   (xdrproc_t) xdr_nomeruota, (char *) argv[3],
				   (xdrproc_t) xdr_ruota, (char *) &res,
				   tout)) != RPC_SUCCESS) {
	    clnt_perror(transp, "rpc");
	    exit(-1);
	}
	StampaRuota(&res);
    }

    if(argv[2][0] == 'a') {
	//argv[0]  <server address>  a
	//   0            1          2
	lista_ruote estrazione;

	transp = ConnettiClientRPC(argv[1], LOTTO_PROG_NUM, LOTTO_VERS_NUM);

	if((call_state = clnt_call(transp, LOTTO_LEGGI_TUTTO,
				   (xdrproc_t) xdr_void, NULL,
				   (xdrproc_t) xdr_lista_ruote_in, (char *) &estrazione,
				   tout)) != RPC_SUCCESS) {
	    clnt_perror(transp, "rpc");
	    exit(-1);
	}
	StampaListaRuote(&estrazione);
    }

    if(argv[2][0] == 'w') {
	//argv[0]  <server address>  w
	//   0            1          2
	lista_ruote estrazione;

	transp = ConnettiClientRPC(argv[1], LOTTO_PROG_NUM, LOTTO_VERS_NUM);

	if((call_state = clnt_call(transp, LOTTO_LEGGI_TUTTO,
				   (xdrproc_t) xdr_void, NULL,
				   (xdrproc_t) xdr_lista_ruote_in, (char *) &estrazione,
				   tout)) != RPC_SUCCESS) {
	    clnt_perror(transp, "rpc");
	    exit(-1);
	}
	StampaListaRuote(&estrazione);
    }

    exit(0);
}

CLIENT *ConnettiClientRPC(char *server_name, u_long prognum, u_long versnum)
{
    CLIENT *transp;
    struct hostent *hp;
    struct sockaddr_in serv;
    int sock = RPC_ANYSOCK;

    if((hp = gethostbyname(server_name)) == NULL) {
	fprintf(stderr, "server inesistente\n");
	exit(1);
    }
    bcopy(hp->h_addr, &serv.sin_addr, hp->h_length);
    serv.sin_family = AF_INET;
    serv.sin_port = 0;
    if((transp = clnttcp_create(&serv, prognum, versnum,
				&sock, 0, 0)) == NULL) {
	clnt_pcreateerror("errore collegamento al server\n");
	exit(1);	    
    }

    return transp;
}




