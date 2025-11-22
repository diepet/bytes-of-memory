#include "counter.h"

#include <sys/socket.h>
#include <time.h>
#include <netdb.h>

main(int argc, char **argv)
{

	struct hostent *hp;
	CLIENT *client;
	struct sockaddr_in server;
	int sock = RPC_ANYSOCK;
	due_contatori counters;
	unsigned long accessi;
	long mod[2];
	struct timeval pertry_timeout;
	enum clnt_stat clnt_stat;

	if ((argc !=4) && (argc !=3)){
		fprintf(stderr,"Usage %s <hostname> [ra]|[int int]\n",
				argv[0]);
		exit(-1);
	}


	if((hp = gethostbyname(argv[1])) == NULL) {
		fprintf(stderr, "Ma chi sarebbe questo %s\n", argv[1]);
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
	
	
	if (*argv[2] == 'r'){ 	/* richiedo il reset dei counter */
		clnt_stat = clnt_call(
			client,
			RESET_COUNTERS,
			(xdrproc_t) xdr_void, 0, 
			(xdrproc_t) xdr_due_contatori, (char *)&counters,
			pertry_timeout
		);

		if (clnt_stat != RPC_SUCCESS) {
			clnt_perror(client, "rpc");
			exit(-1);
		}
		fprintf(stderr,"Reset riuscito\n");
		exit(0);
	}

	if (*argv[2] == 'a'){ 	/* richiedo il numero di accessi */
		clnt_stat = clnt_call(
			client,
			ACCESS_COUNT,
			(xdrproc_t) xdr_void, 0, 
			(xdrproc_t) xdr_u_long, (char *)&accessi,
			pertry_timeout
		);

		if (clnt_stat != RPC_SUCCESS) {
			clnt_perror(client, "rpc");
			exit(-1);
		}

		printf("Numero accessi %d\n", accessi);
		exit(0);
	}

	
	mod[0] = atoi(argv[2]);
	mod[1] = atoi(argv[3]);
	clnt_stat = clnt_call( client,
			MODIFY_COUNTERS,
			(xdrproc_t) xdr_due_long, (char *)mod, 
			(xdrproc_t) xdr_due_contatori, (char *)&counters,
			pertry_timeout
		);
	
	if (clnt_stat != RPC_SUCCESS) {
		clnt_perror(client, "rpc");
		exit(-1);
	}
	printf("Nuovi valori dei contatori: %d\t%d\n", 
			counters.primo, counters.secondo);
	exit(0);

}

	

