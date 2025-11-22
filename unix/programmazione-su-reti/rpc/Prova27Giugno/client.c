#include <stdio.h>
#include "parole.h"  
 
main(int argc, char **argv){

	CLIENT *clnt;
	char *server;
	char comando;
	char buffer[512];
	char lettura[4][160];

 	if (argc < 2) {
	    fprintf(stderr, "usage: %s host [a|c|r|d] [parola]\n", argv[0]);
	    exit(1);
 	}
	
 	server = argv[1];
	
 	clnt = clnt_create(server, PAROLEPROG, PAROLEVERS, "tcp");
 	if (clnt == (CLIENT *)NULL) {
	    clnt_pcreateerror(server);
	    exit(1);
 	}
	
	if(argc == 4 && *argv[2] == 'a') {
	    parola_t input;
	    int *result;

	    strncpy(input, argv[3], MAXLEN);
	    if(!(result = add_1(input, clnt))) {
		clnt_perror(clnt, server);
		exit(1);
	    }
	    
	    printf("%d\n", *result);

	} else if(argc == 4 && *argv[2] == 'c') {
	    parola_t input;
	    int *result;

	    strncpy(input, argv[3], MAXLEN);
	    if(!(result = search_1(input, clnt))) {
		clnt_perror(clnt, server);
		exit(1);
	    }
	    printf("%d\n", *result);
	    
	} else if(argc == 4 && *argv[2] == 'r') {
	    parola_t input;
	    int *result;

	    strncpy(input, argv[3], MAXLEN);
	    if(!(result = remove_1(input, clnt))) {
		clnt_perror(clnt, server);
		exit(1);
	    }
	    printf("%d\n", *result);

	} else if(argc == 3 && *argv[2] == 'd') {
	    nodo_t *result;

	    if(!(result = dump_1(NULL, clnt))) {
		clnt_perror(clnt, server);
		exit(1);
	    }

	    if(result->count == -1) 
		printf("La lista è vuota!\n");
	    else {
		while(result) {
		    printf("%s %d\n", result->parola, result->count);
		    result = result->next;
		}
	    }		
	} else {
	    fprintf(stderr, "usage: %s host [a|c|r|d] [parola]\n", argv[0]);
	    exit(1);	    
	}

 	clnt_destroy(clnt);
 	exit(0);
}

