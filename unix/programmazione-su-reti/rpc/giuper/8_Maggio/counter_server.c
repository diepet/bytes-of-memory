/* RPC
	high level example
	single counter 
				*/

#include <stdio.h>
#include <rpc/rpc.h>
#include "counter.h"

static unsigned long counter=0;

char *
inc_counter_proc(char *indata)
{

	counter++;
	return ((char *) &counter);

}

char *
dec_counter_proc(char *indata)
{

	counter--;
	return ((char *) &counter);

}
	
 
main(int argc, char **argv)
{

	registerrpc(RCOUNTERPROG,RCOUNTERVERS,RINC_COUNTERPROC_NUM,
		inc_counter_proc, xdr_void, xdr_u_long);

	registerrpc(RCOUNTERPROG,RCOUNTERVERS,RDEC_COUNTERPROC_NUM,
		dec_counter_proc, xdr_void, xdr_u_long);

	svc_run();
	fprintf(stderr,"Error: svc_run returned\n");
	exit(1);
}

