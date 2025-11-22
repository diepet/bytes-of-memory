/*                             DUMP.CPP
		PROGRAMMA PER LA VISUALIZZAZIONE ESADECIMALE
		ED ASCII DI UN FILE.
		REALIZZATO DAL MITICO 5øGRUPPO DELLA 4øG inf
		COMPOSTO DAI MITICI:
		CATALDO CIRO,FILOSA DOMENICO,MIELE DARIO,
		PETTISANI DIEGO,SARDI ENZO.
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>1

main(int argc,char *argv[])
 {
  FILE *fp;
  int i;
  unsigned char ch;
  long p;
  char buffer[20];

  if(argc<2)
   {
    printf("\aLa sintassi Š:DUMP <nome file> \n");
    printf("Se vuoi leggere anche il codice ascii la sintassi Š:DUMP <nome file> A \n");
    exit(0);
   }

  if((fp=fopen(argv[1],"rb"))==NULL)
   {
    printf("Il file selezionato non esiste\n");
    exit(1);
   }

  i=16;
  p=0;

  while(!feof(fp))
   {
    ch=getc(fp);
    if(!feof(fp))
     {
      if(i>15)
       {
	printf("\n%04x ",p);
	p=p+16;
	i=0;
	strcpy(buffer,"                 ");
       }
      printf("%02x ",ch);
      argv[2][0]=tolower(argv[2][0]);
      if(argv[2][0]=='a')
       {
	if(ch>31) buffer[i]=ch;
       }
      if(i==7) printf(" ");
      if(i==15) printf(" %s",buffer);
      i++;
     }
   }
  if(i<16)
   {
    if(i<8) printf(" ");
    while(i++<16) printf("  ");
    printf(" %s",buffer);
   }
  printf("\n");
  fclose(fp);
  return(0);
 }