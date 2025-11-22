/* RPC 
	high level example
	double counter 		*/

#include <stdio.h>
#include <rpc/rpc.h>
#include "counter.h"

main(int argc, char **argv)
{

	duecounter r_counter;
	int stat;
	char ops[2];

	if ((argc != 4)&&(argc!=3)){	
		fprintf(stderr,"usage: %s [r] [[+-] [+-]] hostname\n", argv[0]);
		exit(-1);
	}

	ops[0]=*argv[1];

	if (ops[0]=='r'){
		stat=callrpc(argv[2], RCOUNTERPROG, RCOUNTERVERS, 
				RESETCOUNTERPROC_NUM,
				(xdrproc_t) xdr_void, 0,
				(xdrproc_t) xdr_duecounter, (char *) &r_counter);
		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}
		printf ("i contatori remoti su %s hanno valore %d %d\n",
			argv[2],r_counter.primo, 
			r_counter.secondo);
		exit(0);
	}
	else{
		ops[1]=*argv[2];

		stat=callrpc(argv[3], RCOUNTERPROG, RCOUNTERVERS, 
				RCOUNTERPROC_NUM,
				(xdrproc_t) xdr_duechar, ops,
				(xdrproc_t) xdr_duecounter, (char *)&r_counter);
		if (stat<0){
			clnt_perrno(stat);
			exit(1);
		}
	}


	printf ("i contatori remoti su %s hanno valore %d %d\n",
		argv[3],r_counter.primo, 
		r_counter.secondo);

	exit(0);

}
