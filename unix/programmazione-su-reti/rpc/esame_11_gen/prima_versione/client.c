#include <stdio.h>
#include "db.h"  
 
main(int argc, char **argv){

	CLIENT *clnt;
	char *server;
	FILE * file_input, * file_output;
	char comando;
	char buffer[512];
	char lettura[4][160];

 	if (argc != 2) {
  		fprintf(stderr, "usage: %s host \n", argv[0]);
  		exit(1);
 	}
 
 	server = argv[1];

 	clnt = clnt_create(server, DBPROG, DBVERS, "tcp");
 	if (clnt == (CLIENT *)NULL) {
  		clnt_pcreateerror(server);
  		exit(1);
 	}
 
	if(!(file_input = fopen("rpc11gen.in", "r"))) {
	    fprintf(stderr, "open error rpc11gen.in\n");
	    exit(-1);
	}

	if(!(file_output = fopen("rpc11gen.out", "w"))) {
	    fprintf(stderr, "open error rpc11gen.out\n");
	    exit(-1);
	}
	
	/*Input*/
	while( fgets(buffer, 512, file_input) ){
	    sscanf(buffer,"%c %s %s %s %s", &comando, lettura[0], 
		   lettura[1], lettura[2], lettura[3]);
	    
	    switch(comando) {

		case 'n':
		case 'c':
		case 'r':
		case 's':
		{
		    char *input = malloc(MAXLEN);
//		    char input[MAXLEN];
//		    const char *input = malloc(MAXLEN);
		    db_nodo_t *result;

		    strcpy(input, lettura[0]);

		    switch(comando) {
			case 'n':
			    result = nome_1((char **) &input, clnt);
			    break;
			case 'c':
			    result = cognome_1((char **) &input, clnt);
			    break;
			case 'r':
			    result = ruolo_1((char **) &input, clnt);
			    break;
			case 's':
			{
			    int salario = atoi(input);

			    result = salario_1(&salario, clnt);
			    break;
			}
		    }

		    if (!result) {
			clnt_perror(clnt, server);
			exit(1);
		    }

		    fprintf(file_output,"%c %s ", comando, lettura[0]);

		    if(result->giocatore.salario > 0) {
			while(result) {
			    fprintf(file_output, "%s %s %s %d - ", 
				    result->giocatore.nome,
				    result->giocatore.cognome,
				    result->giocatore.ruolo,
				    result->giocatore.salario);
			    result = result->next;				
			}
		    }
		    fprintf(file_output, "\n");
		    break; 		
		}
		
		case 'a': 
		{
		    giocatore_t input;
		    void *result;

		    strcpy(input.nome, lettura[0]);
		    strcpy(input.cognome, lettura[1]);
		    strcpy(input.ruolo, lettura[2]);
		    input.salario = atoi(lettura[3])
;
		    result = aggiunta_1(&input, clnt);

		    if (result == NULL) {
			clnt_perror(clnt, server);
			exit(1);
		    }

		    fprintf(file_output,"%c %s %s %s %d\n", comando, 
			    input.nome, input.cognome, input.ruolo, 
			    input.salario);
		    break;
		}		

	    }
	}

	fclose(file_input);
	fclose(file_output);

 	clnt_destroy(clnt);
 	exit(0);
}

