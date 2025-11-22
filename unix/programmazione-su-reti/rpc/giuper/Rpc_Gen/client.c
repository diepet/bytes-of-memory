#include <stdio.h>
#include "msg.h"  
 
main(int argc, char **argv){

	CLIENT *clnt;
	int *result;
	char *server, *message;
 
 	if (argc != 3) {
  		fprintf(stderr, "usage: %s host message\n", argv[0]);
  		exit(1);
 	}
 
 	server = argv[1];
 	message = argv[2];
 	clnt = clnt_create(server, MESSAGEPROG, PRINTMESSAGEVERS, "udp");
 	if (clnt == (CLIENT *)NULL) {
  		clnt_pcreateerror(server);
  		exit(1);
 	}
 
 	result = printmessage_1(&message, clnt);
 	if (result == (int *)NULL) {
  		clnt_perror(clnt, server);
  		exit(1);
 	}

	 if (*result == 0) {
  		fprintf(stderr, "%s: could not print your message\n",argv[0]);
  		exit(1);
 	}
 
 	printf("Message delivered to %s\n",server);
 	clnt_destroy(clnt);
 	exit(0);
}
