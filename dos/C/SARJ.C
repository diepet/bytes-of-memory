/*
   Questo programma Š stato realizzato per poter scompattare file multipli
   ARJ cancellandoli contemporaneamente, liberando spazio sull'Hard Disk
   durante la loro scompattazione. Il programma deve essere eseguito SOLO
   se tutti file ARJ si trovano sull'Hard Disk e nella stessa directory.

				     Realizzato da Diego Pettisani - 1996
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main(int argc,char *argv[])
 {
  int n, max;
  char string[80];
  FILE *fp;

  if(argc == 1)
   {
    printf("\nSARJ - Special Arj\n");
    printf("Questo programma scompatta file multipli ARJ e li cancella contemporaneamente.\n");
    printf("Eseguire il programma SOLO se tutti file si trovano sull'Hard Disk e nella\n");
    printf("stessa directory.\n");
    printf("La sintassi Š:");
    printf("\nSARJ <nome file (senza estensione)> <directory destinazione> <numero dei file>\n");
   }

  if(argc == 2)
   {
    printf("\nManca la directory di destinazione\n");
    printf("La sintassi Š:");
    printf("\nSARJ <nome file (senza estensione)> <directory destinazione> <numero dei file>\n");
   }

  if(argc == 3)
   {
    printf("\nManca il numero dei file da scompattare\n");
    printf("La sintassi Š:");
    printf("\nSARJ <nome file (senza estensione)> <directory destinazione> <numero dei file>\n");
   }

  if(argc > 4)
   {
    printf("\nTroppi parametri\n");
    printf("La sintassi Š:");
    printf("\nSARJ <nome file (senza estensione)> <directory destinazione> <numero dei file>\n");
   }

  if(argc == 4)
   {
    max = atoi(argv[3]);
    sprintf(string, "%s.ARJ", argv[1]);
    fp = fopen(string, "r");
    if(fp != NULL)
     {
      sprintf(string, "arj x -y %s.ARJ %s", argv[1], argv[2]);
      system(string);
      sprintf(string, "%s.ARJ", argv[1]);
      remove(string);
      for(n=1; n<=max; n++)
       {
	sprintf(string, "arj x -y %s.A%02d %s", argv[1], n, argv[2]);
	system(string);
	sprintf(string, "%s.A%02d", argv[1], n);
	remove(string);
      }
     }
    else
     {
      sprintf(string, "%s.001", argv[1]);
      fp = fopen(string, "r");
      if(fp != NULL)
       {
	sprintf(string, "arj x -y %s.001 %s", argv[1], argv[2]);
	system(string);
	sprintf(string, "%s.001", argv[1]);
	remove(string);
	for(n=2; n<=max; n++)
	 {
	  sprintf(string, "arj x -y %s.%03d %s", argv[1], n, argv[2]);
	  system(string);
	  sprintf(string, "%s.%03d", argv[1], n);
	  remove(string);
	 }
       }
      else
	printf("\nIl file non esiste\n");
     }
   }
  return(0);
 }