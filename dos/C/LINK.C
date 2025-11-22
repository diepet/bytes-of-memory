/*
  Programma che gestisce i link fra i vari record

	     Realizzato da Diego Pettisani - 1995
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

#define MAX 100

#define X 30
#define Y 11

char *menu[] = {"   PROGRAMMA LINK     ",
		"1.INSERIMENTO RECORD  ",
		"2.CANCELLA RECORD     ",
		"3.LETTURA FILE        ",
		"4.USCITA              " };



void ins_record();      /* procedura per l' inserimento di record     */
void del_record();      /* procedura per la cancellazione di record   */
void let_record();      /* procedura per la stampa sul video del file */

struct {                /* definizione struttura record */
	char Nome[20];
	int link;
       } record;

FILE *fp;

main()
 {
   int sw,c;

   while (1)
    {
     clrscr();
     for(c=0; c<5; c++)
      {
       gotoxy(X,Y+c);
       printf("%s",menu[c]);
      }
     gotoxy (1,18);
     sw = getch();
     switch (sw)
       {
	  case '1': ins_record();
		    break;
	  case '2': del_record();
		    break;
	  case '3': let_record();
		    break;
	  case '4': exit(0);
		    break;
       }
    }
 }   /* end of main */

void ins_record()
 {
  int i, n;           /* indici */
  int fr, lr;         /* record libero */
  char string[40];    /* stringa di input */

  fp = fopen("LINK.DAT","rb+");            /* apertura file e azzeramento */
   if (fp == NULL)                         /* link in caso che il file    */
    {                                      /* non esista                  */
     fp = fopen("LINK.DAT","wb+");
     record.link = -1;
     for (i=0; i<MAX; i++)
      {
       fseek(fp, i*sizeof(record), 0);
       fwrite(&record, sizeof(record), 1, fp);
      }
    }
  printf("INSERIMENTO\n");
  printf("Inserisci il nome:");
  gets(string);

  for(i=0; i<MAX; i++)                       /* controllo */
   {
    fseek(fp, i*sizeof(record), 0);
    fread(&record, sizeof(record), 1, fp);
    n = strcmpi(string, record.Nome);
    if ((n == 0) && (record.link >= 0))
     {
      printf("\nIl nome Š gi… stato inserito \a");
      getch();
      return;
     }
   }

  record.link = 4361; /* altrimenti non funziona il ciclo while seguente */

  fr = 0;                                    /* ricerca del primo record */
  while ((record.link >= 0) && (fr < MAX))   /* libero                   */
   {
    fr ++;
    fseek(fp, fr*sizeof(record), 0);
    fread(&record, sizeof(record), 1, fp);
   }

  lr = 0;                                    /* ricerca dell' ultimo */
  while ((record.link != 0) && (lr < MAX))   /* record               */
   {
    lr ++;
    fseek(fp, lr*sizeof(record), 0);
    fread(&record, sizeof(record), 1, fp);
   }

  fseek(fp, fr*sizeof(record), 0);           /* scrittura del nome   */
  strcpy(record.Nome, string);               /* nel file             */
  record.link = 0;
  fwrite(&record, sizeof(record), 1, fp);

  fseek(fp, lr*sizeof(record), 0);           /* aggiornamento link  */
  fread(&record, sizeof(record), 1, fp);     /* dell' ultimo record */
  record.link = fr;
  fseek(fp, lr*sizeof(record), 0);
  fwrite(&record, sizeof(record), 1, fp);

  fclose(fp);
 }  /* end of insert */

void del_record()
 {
  int pos, i, n;      /* indici */
  int ctrl;           /* indice di controllo */
  int rd, pl;         /* input record, link precedente */
  char buffer[5];     /* buffer di input */
  char string[40];

  ctrl = 0;
  fp = fopen("LINK.DAT","rb+");
   if (fp == NULL)
    { printf("\nNon esiste un dato da cancellare"); getch(); return; }

  printf("CANCELLAZIONE \n");
  printf("Quale nome desideri cancellare:");
  gets (string);                             /* input record          */

  for(i=0; i<MAX; i++)                       /* ricerca del record rd */
   {
    fseek(fp, i*sizeof(record), 0);
    fread(&record, sizeof(record), 1, fp);
    n = strcmpi(record.Nome, string);
    if (n == 0)
      rd = i;
    else
     {
      ctrl ++;
      if (ctrl == MAX)
       {
	printf("Il nome non esiste");
	getch();
       }
     }
   }

  fseek(fp, rd*sizeof(record), 0);           /* memorizzazione del link */
  fread(&record, sizeof(record), 1, fp);     /* del record rd in pl     */
  pl = record.link;

  record.link = -1;                          /* cancellazione del       */
  fseek(fp, rd*sizeof(record), 0);           /* record rd               */
  fwrite(&record, sizeof(record), 1, fp);

  for (i=0; i<MAX; i++)                      /* ricerca e aggiornamento */
   {                                         /* del record pl           */
    fseek(fp,i*sizeof(record),0);
    fread(&record, sizeof(record), 1, fp);
    if (record.link == rd)
     {
      record.link = pl;
      fseek(fp,i*sizeof(record),0);
      fwrite(&record, sizeof(record), 1, fp);
     }
   }
  fclose(fp);
 }  /* end of delete */

void let_record()
 {
  clrscr();
  int i,ctrl;

  ctrl = 1;
  fp = fopen("LINK.DAT","rb+");
   if (fp == NULL)
    { printf("Non esiste nessun dato\a"); getch(); return; }

  printf("\n\t\t  RECORD    NOME       \t\tLINK");
  for(i=1; i<MAX; i++)
   {
    fseek(fp, i*sizeof(record), 0);
    fread(&record, sizeof(record), 1, fp);
    if(record.link >= 0)
      printf("\n\t\t  %-9d %-12s \t%d",i,record.Nome,record.link);
    else
     {
      ctrl ++;
      if (ctrl == MAX)
       { clrscr(); printf("Non esiste nessun dato\a"); }
     }
   }
  getch();
 }  /* end of reading */