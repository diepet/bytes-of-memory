#include <stdio.h>
#include <io.h>

#define MAX_SEQ 1457600

void Unisci(char *group, char *extension);

int main(int argc, char *argv[])
{
   if(argc != 3)
      printf("Sintassi: dividi <nome gruppo file> <estensione file>\n");
   else
      Unisci(argv[1], argv[2]);
   return 0;
}

void Unisci(char *group, char *extension)
{
   FILE *fr, *fw;
   char filename[13];
   char tempfilename[13];
   int ch;
   long i;
   int seq = 1;

   sprintf(tempfilename, "%s.1", group);
   if(access(tempfilename, 0) == -1) {
      printf("%s\n", tempfilename);
      printf("Gruppo non trovato!\n");
      exit(-1);
   }

   sprintf(filename, "%s.%s", group, extension);
   if( (fw = fopen(filename, "wb")) == NULL) {
      printf("ERRORE APERTURA FILE DI SCRITTURA!!\n");
      exit(-1);
   }

   while( (fr = fopen(tempfilename, "rb")) != NULL) {
      printf("Sto unendo da %s...\n", tempfilename);
      while(!feof(fr)) {
	 ch = fgetc(fr);
	 if(!feof(fr)) fputc(ch, fw);
      }
      fclose(fr);
      sprintf(tempfilename, "%s.%d", group, ++seq);
   }
   fclose(fw);
}