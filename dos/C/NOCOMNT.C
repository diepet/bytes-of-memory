#include <stdio.h>
#include <conio.h>

typedef enum { FALSE, TRUE } bool;

void CopiaSenzaCommenti(FILE *inp, FILE *outp);

main(int argc, char *argv[])
{
  FILE *fout, *fin;

  if(argc == 1) {
      printf("NOCOMNT  Ver 1.0\n");
      printf("Questo programma copia un file sorgente c in un altro file eliminando\n");
      printf("i commenti\n\n");
      printf("SINTASSI : NOCOMNT <file sorgente> <file destinazione>\n\n");
      return(0);
  }
  if(argc != 3) {
      printf("NOCOMNT  Ver 1.0\n");
      printf("Errore di sintassi\n\n");
      printf("SINTASSI : NOCOMNT <file sorgente> <file destinazione>\n\n");
      return(0);
  }

  if((fin = fopen(argv[1], "rb")) == NULL) {
      printf("File sorgente non trovato\n");
      return(0);
  }
  fout = fopen(argv[2], "wb");
  CopiaSenzaCommenti(fin, fout);
  fclose(fin);
  fclose(fout);
}

void CopiaSenzaCommenti(FILE *inp, FILE *outp)
{
   int ch, nch;
   bool flag;

   flag = FALSE;
   while((ch = getc(inp)) != EOF) {
       if(flag) {
	   if(ch == '*') {
	       nch = getc(inp);
	       if(nch == '/') {
		   flag = FALSE;
		   nch = getc(inp);
		   if(nch != '\n' || nch != '\0' || nch != 13) ungetc(nch, inp);
	       } else {
		   ungetc(nch, inp);
	       }
	   }
       } else {
	   if(ch == '/') {
	       nch = getc(inp);
	       if(nch == '*') {
		   flag = TRUE;
	       } else {
		   ungetc(nch, inp);
	       }
	   }
	   if(!flag) putc(ch, outp);
       }
   }
}