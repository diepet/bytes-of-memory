#include <stdio.h>
#include <io.h>

long FileLength(int handle);
int CompareFiles(FILE *f1, FILE *f2);

void main(int argc,char *argv[])
{
   FILE *f1, *f2;

   if(argc == 1) {
       printf("Compare Ver 1.0\n");
       printf("Sintassi : compare <nome file 1> <nome file 2>\n");
       printf("Questo programma confronta se due file sono perfettamente uguali\n");
   } else if(argc == 2) {
       printf("Compare Ver 1.0\n");
       printf("Sintassi : compare <nome file 1> <nome file 2>\n");
       printf("Inserisci il nome del secondo file da confrontare\n");
   } else if(argc == 3) {
       f1 = fopen(argv[1], "rb");
       f2 = fopen(argv[2], "rb");
       switch(CompareFiles(f1, f2)) {
	    case -2 : printf("\nErrore : Il file %s inesistente\n", argv[2]);
		      break;
	    case -1 : printf("\nErrore : Il file %s inesistente\n", argv[1]);
		      break;
	    case  0 : printf("\nI file sono differenti\n");
		      break;
	    case  1 : printf("\nI file sono perfettamente uguali\n");
       }
       fclose(f1);
       fclose(f2);
   } else {
       printf("Compare Ver 1.0\n");
       printf("Sintassi : compare <nome file 1> <nome file 2>\n");
       printf("Troppi argomenti\n");
   }
}

/*
 * Funzione : FileLength
 * Uso : len = FileLength(handle);
 * Restituisce la lunghezza di un file rappresentato da handle
 */
long FileLength(int handle)
{
   return filelength(handle);
}

/*
 * Funzione : CompareFiles
 * Uso : result = CompareFiles(file1, file2);
 * La funzione confronta l'uguaglianza tra due file.
 * Il valore restituito pu• essere :
 * -2 : se f2 non esiste
 * -1 : se f1 non esiste
 *  0 : se i due file non sono uguali
 *  1 : se i due file sono uguali
 */
int CompareFiles(FILE *f1, FILE *f2)
{
   int ch1, ch2;

   if(!f1) return -1;
   if(!f2) return -2;
   if(FileLength(fileno(f1)) == FileLength(fileno(f2))) {
      do {
	   ch1 = fgetc(f1);
	   ch2 = fgetc(f2);
      } while(!feof(f1) && ch1 == ch2);
   } else return 0;
   return feof(f1) && ch1 == ch2;
}