#include <stdio.h>
#include <dir.h>

#define BUFFERSIZE 1024

long FileSize(FILE *stream);
void Reverse(FILE *fr, FILE *fw);
void Invert(char *buffer, long n);
void ConvertToTds(char *filename);

int main(void)
{
   struct ffblk ffblk;
   int done;

   done = findfirst("*.mp3",&ffblk,0);

   if(done != 0)  printf("Non ci sono file .tds da convertire in questa directory!!\n");
   else {
      printf("Conversione in tds:\n");
      while (!done) {
	 printf("  %s\n", ffblk.ff_name);
	 ConvertToTds(ffblk.ff_name);
	 done = findnext(&ffblk);
      }
      printf("Conversione dei file .mp3 presenti nella directory terminata\n");
   }

   return 0;
}

long FileSize(FILE *stream)
{
   long curpos, length;

   curpos = ftell(stream);
   fseek(stream, 0L, SEEK_END);
   length = ftell(stream);
   fseek(stream, curpos, SEEK_SET);
   return length;
}

void Invert(char *buffer, long n)
{
   long i, middle = n / 2;
   char temp;

   if(!buffer) return;

   for(i=0; i<middle; i++) {
       temp = buffer[i];
       buffer[i] = buffer[n - 1 - i];
       buffer[n - 1 - i] = temp;
   }
}

void Reverse(FILE *fr, FILE *fw)
{
   long i, length, num_blocks, rest_bytes;
   char buffer[BUFFERSIZE];

   if(fr == NULL || fw == NULL) return;

   length = FileSize(fr);

   if(length > BUFFERSIZE) {
      num_blocks = length / BUFFERSIZE;
      rest_bytes = length % BUFFERSIZE;

      fseek(fr, 0, SEEK_END);
      fseek(fr, -BUFFERSIZE, SEEK_CUR);
      for(i=1; i<=num_blocks; i++) {
	 fread(buffer, sizeof(char), BUFFERSIZE, fr);
	 Invert(buffer, BUFFERSIZE);
	 fwrite(buffer, sizeof(char), BUFFERSIZE, fw);
	 fseek(fr, -2 * BUFFERSIZE, SEEK_CUR);
      }

      if(rest_bytes > 0) {
	fseek(fr, 0, SEEK_SET);
	fread(buffer, sizeof(char), rest_bytes, fr);
	Invert(buffer, BUFFERSIZE);
	fwrite(buffer, sizeof(char), rest_bytes, fw);
      }
   } else {
      fseek(fr, 0, SEEK_END);
      fseek(fr, -1, SEEK_CUR);
      for(i=0; i<length; i++) {
	 fputc(fgetc(fr), fw);
	 fseek(fr, -2, SEEK_CUR);
      }
   }
}

void ConvertToTds(char *filename)
{
   FILE *fr, *fw;
   char filemp3[13];
   int i;

   if(!filename) return;

   if( (fr = fopen(filename, "rb")) == NULL) {
	printf("File %s non esistente\n", filename);
	exit(-1);
   }

   for(i=0; i<8 && filename[i] != '.' && filename[i] != ' '; i++)
       filemp3[i] = filename[i];
   filemp3[i] = '.';  filemp3[i + 1] = 't';  filemp3[i + 2] = 'd';
   filemp3[i + 3] = 's';  filemp3[i + 4] = '\0';

   if( (fw = fopen(filemp3, "wb")) == NULL) {
	printf("Errore apertura file %s\n", filemp3);
	exit(-1);
   }

   Reverse(fr, fw);

   fclose(fr);
   fclose(fw);
}