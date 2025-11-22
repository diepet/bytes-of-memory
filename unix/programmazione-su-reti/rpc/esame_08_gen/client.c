#include <stdio.h>
#include "minimail.h"  
 
main(int argc, char **argv){

	CLIENT *clnt;
	char *server;
	FILE * file_input, * file_output;
	char comando;
	char buffer[512];
	char lettura[3][160];

 	if (argc != 2) {
  		fprintf(stderr, "usage: %s host \n", argv[0]);
  		exit(1);
 	}
 
 	server = argv[1];

 	clnt = clnt_create(server, MAILPROG, MAILVERS, "udp");
 	if (clnt == (CLIENT *)NULL) {
  		clnt_pcreateerror(server);
  		exit(1);
 	}
 
	file_input = fopen("rpc8gen.in", "r");
	file_output = fopen("rpc8gen.out", "w");
	
	/*Input*/
	while( fgets(buffer, 512, file_input) ){
	    sscanf(buffer,"%c %s %s %s", &comando, lettura[0], lettura[1], lettura[2]);
	    switch(comando){
		case 'c': 
		{
		    crea_input input;
		    int * result;
		    strcpy(input.nome, lettura[0]);
		    strcpy(input.password, lettura[1]);
		    result = crea_1(&input, clnt);
		    if (result == (int *)NULL) {
			clnt_perror(clnt, server);
			exit(1);
		    }
		    fprintf(file_output,"%c %s %s %d\n", comando, lettura[0], lettura[1], *result);
		    break; 		
		}
		case 'i': 
		{
		    
		    invia_input input;
		    int * result;
		    		 
		    input.id=atoi(lettura[0]);
		    strcpy(input.msg, lettura[1]);
		    result = invia_1(&input, clnt);
		    if (result == (int *)NULL) {
			clnt_perror(clnt, server);
			exit(1);
		    }
		    fprintf(file_output,"%c %s %s %d\n", comando, lettura[0], lettura[1], *result);
		    break; 		
		}

		case 'l': 
		{
		    leggi_input input;
		    char **result = NULL;

		    input.id = atoi(lettura[0]);
		    strcpy(input.password, lettura[1]);
		    result = leggi_1(&input, clnt);
		    if (result == (char **)NULL) {
			clnt_perror(clnt, server);
			exit(1);
		    }
		    fprintf(file_output,"%c %s %s %s\n", comando, lettura[0], lettura[1], *result);
		    break;
		}

		case 'p': 
		{
		    password_input input;
		    int * result;

		    input.id = atoi(lettura[0]);
		    strcpy(input.vecchia, lettura[1]);
		    strcpy(input.nuova, lettura[2]);
		    result = password_1(&input, clnt);

		    if (result == NULL) {
			clnt_perror(clnt, server);
			exit(1);
		    }

		    fprintf(file_output,"%c %s %s %d\n", comando, lettura[0], lettura[1], *result);
		    break;
		}
		
	    }
	}

	fclose(file_input);
	fclose(file_output);

 	clnt_destroy(clnt);
 	exit(0);
}

