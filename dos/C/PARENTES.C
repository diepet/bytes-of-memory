/*
		 PARENTE.CPP
		 PROGRAMMA PER L'INIVIDUAZIONE DELLA POSIZIONE
		 DELLE PARENTESI DI APERTURA E CHIUSURA ALL'IN_
		 TERNO DI UNA STRINGA
		 ESEGUITO DAL GRUPPO Nø4
		 COMPOSTO DA:CATALDO,FILOSA,MIELE,PETTISANI,SARDI
		 IN DATA 25/1/95.

*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define MAX 50

void insert(int);
int extract(int);

int  indice;            /* INDICE DELLO STACK */
int  vett [MAX];        /* STACK              */

main()
{

     char buffer [50];
     int i;             /* LOCALIZZATORE DELLE PARENTESI CHIUSE */
     int I;             /* LOCALIZZATORE DELLE PARENTESI APERTE */
     int x;             /* VARIABILE DI USO GENERICO            */
     int y,z;           /* CONTATORI DELLE PARENTESI            */

     indice = MAX;

     clrscr();

     printf ("PROGRAMMA DI GESTIONE DELLE PARENTESI \n");
     printf ("eseguito da  CATALDO,MIELE,FILOSA,PETTISANI,SARDI gruppo Nø4\n\n");
     printf ("\n VALORE DA INSERIRE:");
     gets(buffer);

     y=z=0;

     for (i=0; i<MAX; i++)
      {
	if (buffer[i]=='(')
	 {
	  insert(i);
	  y++;
	 }

       if (buffer[i]==')')
	{
	 I=extract(x);
	 z++;
	 printf("La parentesi aperta in posizione %d Š chiusa in posizione %d \n",I,i);
	}
      }
    printf("\nNella stringa sono state localizzate %d parentesi aperte \n",y);
    printf("Nella stringa sono state localizzate %d parentesi chiuse \n",z);

    getch();
    return(0);
}                      /* CHIUSURA DEL MAIN */


void insert (int i)

{
 indice--;
 vett[indice]=i;
}


int extract(int x)

{
  x=vett[indice];
  indice ++;
  return(x);
}