#include <stdio.h>
#include "msg.h"

int *
printmessage_1_svc(char **msg, struct svc_req *req)
{
	static int result;
	FILE *f;

	f = fopen("/tmp/pino","a");
	if (f == (FILE *) NULL) {
		result = 0;
 		return (&result);
	}
	fprintf(f, "%s\n", *msg);
	fclose(f);
	result = 1;
 	return (&result);
}


