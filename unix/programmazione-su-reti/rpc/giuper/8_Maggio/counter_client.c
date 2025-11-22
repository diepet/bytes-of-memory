/* RPC
	high level example
	single counter 
				*/

#include <stdio.h>
#include <rpc/rpc.h>
#include "counter.h"

main(int argc, char **argv)
{

	unsigned long r_counter;
	int stat;

	if (argc != 3){	
		fprintf(stderr,"usage: %s [+-] hostname\n", argv[0]);
		exit(-1);
	}

	if (*argv[1] == '+')
		stat = callrpc(argv[2], RCOUNTERPROG, RCOUNTERVERS, 
				RINC_COUNTERPROC_NUM,
				(xdrproc_t) xdr_void, 0,
				(xdrproc_t) xdr_u_long, (char *)&r_counter);
	else 
		stat = callrpc(argv[2], RCOUNTERPROG, RCOUNTERVERS, 
				RDEC_COUNTERPROC_NUM,
				(xdrproc_t) xdr_void, 0,
				(xdrproc_t) xdr_u_long, (char *)&r_counter);
		
	if (stat<0){
		clnt_perrno(stat);
		exit(1);
	}


	printf ("il contatore remoto su %s ha valore %d\n",argv[2],r_counter);

	exit(0);
}
