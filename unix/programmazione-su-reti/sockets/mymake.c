#include <stdio.h>
#include <stdlib.h>

#define MAKEFILE "Makefile"
#define TEMPFILE "temp"

int main(int argc, char *argv[])
{
    FILE *fr, *fw;
    char buffer[128];

    if(argc != 3 && argc != 5) {
	printf("Uso: mymake <client.c> <server.c>\n");
	printf("oppure: mymake <client.c> <server.c> <client> <server>\n");
	exit(0);
    }

    if( (fr = fopen(MAKEFILE, "rb")) == NULL) {
	printf("Errore: %s non esiste!\n", MAKEFILE);
	exit(-1);
    }

    if( (fw = fopen(TEMPFILE, "wb")) == NULL) {
	printf("Errore apertura file temporaneo!\n", MAKEFILE);
	exit(-1);
    }

    fprintf(fw, "SOURCECLIENT = %s\n", argv[1]);
    fprintf(fw, "SOURCESERVER = %s\n", argv[2]);
    if(argc == 5) {
	fprintf(fw, "PROGCLIENT = %s\n", argv[3]);
	fprintf(fw, "PROGSERVER = %s\n", argv[4]);
	fgets(buffer, 128, fr);
	fgets(buffer, 128, fr);
    }
    fgets(buffer, 128, fr);
    fgets(buffer, 128, fr);
    while(!feof(fr)) {
	fgets(buffer, 128, fr);
	if(!feof(fr)) fputs(buffer, fw);
    }
    fclose(fw);
    fclose(fr);

    system("make clean");
    sprintf(buffer, "cp %s %s", TEMPFILE, MAKEFILE);
    system(buffer);
    unlink(TEMPFILE);
    sprintf(buffer, "make");
    system(buffer);
    exit(0);
}



