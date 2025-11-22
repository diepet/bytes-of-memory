/*
   Questo programma gestisce un file d'archivio organizzando i record
   mediante la tecnica HASH.
   Realizzato dal gruppo 5 - IVø G inf 1994/95 : CATALDO CIRO
						 FILOSA DOMENICO
						 MIELE DARIO
						 PETTISANI DIEGO
						 SARDI ENZO
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

#define X 23
#define Y 11

char *menu[] = {"   PROGRAMMA HASH      ",
		"1) INSERIMENTO RECORD  ",
		"2) LETTURA FILE        ",
		"3) RICERCA RECORD      ",
		"4) CANCELLA RECORD     ",
		"5) EXIT                " };



void ins_record();
void let_record();
void ric_record();
void can_record();

struct Myrec
  {
   int Numerorec;
   char Nome[20];
   char Cognome[20];
   char Indirizzo[40];
   char Numerotel[15];
   char ctrl;
  };
struct Myrec sh;

FILE *fp;
char ch[20],nh[20],ih[50],th[15];
int a,i,add,addr,n,j;
char wh=' ';

main()
 {
   int sw,c;

    while(1)
     {
    clrscr();
    for(c=0;c<6;c++)
     {
      gotoxy(X,Y+c);
      printf("%s",menu[c]);
     }
    gotoxy(1,18);
    sw=getch();
      switch (sw)
       {
	case '1': ins_record();
		 break;
	case '2': let_record();
		 break;
	case '3': ric_record();
		 break;
	case '4': can_record();
		 break;
	case '5': exit(0);
		 break;
       }
     }
   }

void ins_record()
 {
  char cr;

  clrscr();

  fp=fopen("hash.dat","rb+");
  if (fp==NULL)
      fp=fopen("hash.dat","wb+");
  gotoxy(1,10);
  printf("RECORD NUMERO.........  ");
  printf("\nCOGNOME...............");
  printf("\nNOME..................");
  printf("\nINDIRIZZO.............");
  printf("\nNUMERO TELEFONICO.....");
  gotoxy(X,Y);
  gets(ch);

  add=0;
  for(i=0;i<strlen(ch);i++)
    {
      a=ch[i]-65;
      add=add+a;
    }
  addr=(add%100)+1;
  gotoxy(X,Y-1);
  printf("%d",addr);
  gotoxy(X,Y+1);
  gets(nh);
  gotoxy(X,Y+2);
  gets(ih);
  gotoxy(X,Y+3);
  gets(th);

  a=sizeof(sh)*addr;
  fseek(fp,a,0);
  fread(&sh,sizeof(sh),1,fp);
  if(sh.ctrl=='')
   {
    gotoxy(1,Y+7);
    printf("L'indirizzo %d e' gia' occupato\n",addr);
    printf("Contenuto --> %d\n",sh.Numerorec);
    printf("Contenuto --> %s\n",sh.Cognome);
    printf("Contenuto --> %s\n",sh.Nome);
    printf("Contenuto --> %s\n",sh.Indirizzo);
    printf("Contenuto --> %s\n",sh.Numerotel);
    printf("Vuoi sovrascriverla?(s/n):");
    cr=getche();
   }
  if((sh.ctrl!='') || (cr=='s'))
   {
    strcpy(sh.Cognome,ch);
    strcpy(sh.Nome,nh);
    strcpy(sh.Indirizzo,ih);
    strcpy(sh.Numerotel,th);
    sh.ctrl='';
    sh.Numerorec=addr;
    fseek(fp,a,0);
    fwrite(&sh,sizeof(sh),1,fp);
   }
  if(cr=='n')
   {
    for(i=101;i<121;i++)
     {
      sh.ctrl=wh;
      j=sizeof(sh)*i;
      fseek(fp,j,0);
      fread(&sh,sizeof(sh),1,fp);
      if(sh.ctrl!='')
       {
	strcpy(sh.Cognome,ch);
	strcpy(sh.Nome,nh);
	strcpy(sh.Indirizzo,ih);
	strcpy(sh.Numerotel,th);
	sh.ctrl='';
	sh.Numerorec=i;
	fseek(fp,j,0);
	fwrite(&sh,sizeof(sh),1,fp);
	i=125;
       }
     }
   }
  fclose(fp);
 }

void let_record()
 {
  int i,j,f;

  clrscr();
  i=0;
  fp=fopen("hash.dat","rb");
  if(fp==NULL)
    printf("Il file non e' esistente\n");
  else
   {
    printf("RECORD     COGNOME      NOME       INDIRIZZO              TELEFONO\n");
    for(j=0;j<131;j++)
     {
      f=sizeof(sh)*j;
      fseek(fp,f,0);
      fread(&sh,sizeof(sh),1,fp);
      if(sh.ctrl=='')
       {
	printf("  %-8d %-12s %-10s %-22s %s \n",sh.Numerorec,sh.Cognome,sh.Nome,sh.Indirizzo,sh.Numerotel);
	sh.ctrl=wh;
	i++;
       }
     }
   }
  if(i==0)
   {
    clrscr();
    printf("Nel file non e' contenuto nessun dato\n");
   }
  fclose(fp);
  getch();
 }

void ric_record()
 {
  clrscr();
  fp=fopen("hash.dat","rb");
  if(fp==NULL)
    printf("Nel file non e' contenuto nessun dato\n");
  else
   {
    printf("\n\n\nINSERISCI IL COGNOME DA RICERCARE\n");
    gets(ch);

    add=n=0;
    for(i=0;i<strlen(ch);i++)
     {
      a=ch[i]-65;
      add=add+a;
     }
    addr=(add%100)+1;
    a=sizeof(sh)*addr;
    fseek(fp,a,0);
    fread(&sh,sizeof(sh),1,fp);
    i=strcmp(sh.Cognome,ch);
    if(i==0)
     {
      printf("  %-8d %-12s %-10s %-22s %s \n",sh.Numerorec,sh.Cognome,sh.Nome,sh.Indirizzo,sh.Numerotel);
      n++;
     }
    for(j=101;j<131;j++)
     {
      strnset(sh.Cognome,wh,20);
      a=sizeof(sh)*j;
      fseek(fp,a,0);
      fread(&sh,sizeof(sh),1,fp);
      i=strcmp(sh.Cognome,ch);
      if(i==0)
       {
	printf("  %-8d %-12s %-10s %-22s %s \n",sh.Numerorec,sh.Cognome,sh.Nome,sh.Indirizzo,sh.Numerotel);
	n++;
       }
     }
    if(n==0)
     printf("IL COGNOME RICERCATO NON E'INSERITO IN ARCHIVIO\n");
   }
  fclose(fp);
  getch();
 }

void can_record()
 {
  char leggi[5];

  fp=fopen("hash.dat","rb+");
  printf("RECORD NUMERO\n");
  i=atoi(gets(leggi));

  a=sizeof(sh)*i;
  fseek(fp,a,0);
  fread(&sh,sizeof(sh),1,fp);
  if(sh.ctrl=='')
   {
    strnset(sh.Cognome,wh,20);
    strnset(sh.Nome,wh,20);
    strnset(sh.Indirizzo,wh,20);
    strnset(sh.Numerotel,wh,20);
    sh.ctrl=wh;
    fseek(fp,a,0);
    fwrite(&sh,sizeof(sh),1,fp);
    fclose(fp);
   }
  else
   {
    printf("IL RECORD E' GIA' VUOTO \n");
    getch();
   }
 }