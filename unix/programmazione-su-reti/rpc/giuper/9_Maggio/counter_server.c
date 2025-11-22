/* RPC 
	high level example
	double counter 		*/

#include <stdio.h>
#include <rpc/rpc.h>
#include "counter.h"

static duecounter contatori={(unsigned long)0, (unsigned long)0};

char *
counter_proc(char *indata)
{

	fprintf(stderr,"sono in counter_proc\n");
	if (indata[0] == '+')
		contatori.primo++;
	else 
		contatori.primo--;

	if (indata[1] == '+')
		contatori.secondo++;
	else 
		contatori.secondo--;

	return ((char *) &contatori);

}

char *
reset_counter(char *indata)
{

	fprintf(stderr,"sono in reset_counter\n");
	contatori.primo=(unsigned long)0;
	contatori.secondo=(unsigned long)0;

	return ((char *) &contatori);

}
 
main(int argc, char **argv)
{
	
	int res;


	
	res=registerrpc(RCOUNTERPROG,RCOUNTERVERS,RCOUNTERPROC_NUM,
		counter_proc, xdr_duechar, xdr_duecounter);

	res=registerrpc(RCOUNTERPROG,RCOUNTERVERS,RESETCOUNTERPROC_NUM,
		reset_counter, xdr_void, xdr_duecounter);

		

	svc_run();
	fprintf(stderr,"Error: svc_run returned\n");
	exit(1);
}

