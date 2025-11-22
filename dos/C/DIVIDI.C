#include <stdio.h>

#define MAX_SEQ 1457600

void RicavaNomeGruppo(char *str, char *result);
void Dividi(FILE *fp, char *group);

int main(int argc, char *argv[])
{
   FILE *fp;
   char group[9];

   if(argc != 2)
      printf("Sintassi: dividi <nome file>\n");
   else {
      if((fp = fopen(argv[1], "rb")) == NULL)
	  printf("ERRORE: nome file non trovato\n");
      else {
	  RicavaNomeGruppo(argv[1], group);
	  Dividi(fp, group);
	  fclose(fp);
      }
   }
   return 0;
}

void RicavaNomeGruppo(char *str, char *result)
{
   int i = 0;
   for(; *str != '.' && *str != '\0'; str++)
      result[i++] = *str;
   result[i] = '\0';
}

void Dividi(FILE *fp, char *group)
{
   FILE *fw;
   char filename[13];
   int ch;
   long i;
   int seq = 1;

   while(!feof(fp)) {
      sprintf(filename, "%s.%d", group, seq);
      if((fw = fopen(filename, "wb")) == NULL) {
	 printf("ERRORE APERTURA FILE DI SCRITTURA!!\n");
	 exit(-1);
      }
      printf("Sto dividendo in %s...\n", filename);
      for(i=0; i<MAX_SEQ && !feof(fp); i++) {
	 ch = fgetc(fp);
	 if(!feof(fp)) fputc(ch, fw);
      }
      seq++;
      fclose(fw);
   }
}