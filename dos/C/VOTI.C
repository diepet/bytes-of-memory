/*
   VOTI Ver 1.0
   Realizzato da Diego Pettisani - 1995
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define N 25

main()
{
   char buffer[200];
   int i,x;
   int seggi[N];
   unsigned long partiti[5];   /* totale voti per ogni partito  */
   unsigned long tot;          /* totale voti pervenuti         */
   unsigned long perc[5];      /* percentuali dei vari partiti  */
   int seggcont;               /* contatore dei seggi pervenuti */

   for(i=1;i<N;i++) seggi[i]=0;
   for(i=0;i<5;i++) partiti[i]=0;
   seggcont=0;

   clrscr();
   printf(" TOTALE VOTI                PERCENTUALI\n");
   printf("P.D.S.:				           Totale seggi:%d\n",N);
   printf("Forza Italia:                              Seggi pervenuti:\n");
   printf("Alleanza Nazionale:\n");
   printf("Lega Nord:\n");
   printf("TOTALE VOTI:\n");
   gotoxy(1,24);
   printf("Se vuoi uscire dal programma inserisci il numero 0");

   for(i=1;i<N+1;i++)
   while(seggi[i]!=1)
   {
    gotoxy(32,8);
    printf("     ");
    gotoxy(1,8);
    printf("Inserisci il numero del seggio:");
    x=atoi(gets(buffer));

    if(x==0) { clrscr(); return(0); }

    if(x>N) printf("Il seggio non esiste!                   \a");

    if(x<=N)
     {
      if(seggi[x]==0)
       {
	seggcont++;
	gotoxy(1,9);
	printf("					\n");
	printf("					\n");
	printf("					\n");
	printf("					\n");
	printf("					\n");
	printf("					\n");
	printf("					\n");
	seggi[x]=1;
	gotoxy(1,11);
	printf("Voti P.D.S.=");
	x=atoi(gets(buffer));
	partiti[1]=partiti[1]+x;
	gotoxy(8,2);
	printf("%d  ",partiti[1]);
	gotoxy(1,12);
	printf("Voti Forza Italia=");
	x=atoi(gets(buffer));
	partiti[2]=partiti[2]+x;
	gotoxy(14,3);
	printf("%d  ",partiti[2]);
	gotoxy(1,13);
	printf("Voti Alleanza Nazionale=");
	x=atoi(gets(buffer));
	partiti[3]=partiti[3]+x;
	gotoxy(20,4);
	printf("%d  ",partiti[3]);
	gotoxy(1,14);
	printf("Voti Lega Nord=");
	x=atoi(gets(buffer));
	partiti[4]=partiti[4]+x;
	gotoxy(11,5);
	printf("%d  ",partiti[4]);
	gotoxy(60,3);
	printf("%d  ",seggcont);
	tot=partiti[1]+partiti[2]+partiti[3]+partiti[4];
	gotoxy(13,6);
	printf("%d ",tot);
	for(i=1;i<=4;i++)
	{
	 perc[i]=partiti[i]*100/tot;
	 gotoxy(33,i+1);
	 printf("%d% ",perc[i]);
	}
       }
      else
       printf("Il seggio Š gi… stato inserito!\a");
     }
   }
  if(partiti[1]>partiti[2]&&partiti[3]&&partiti[4])
  {
   gotoxy(1,22);
   printf("Il vincitore delle elezioni Š il P.D.S.         ");
  }
  if(partiti[2]>partiti[1]&&partiti[3]&&partiti[4])
  {
   gotoxy(1,22);
   printf("Il vincitore delle elezioni Š Forza Italia      ");
  }
  if(partiti[3]>partiti[1]&&partiti[2]&&partiti[4])
  {
   gotoxy(1,22);
   printf("Il vincitore delle elezioni Š Alleanza Nazionale");
  }
  if(partiti[4]>partiti[1]&&partiti[2]&&partiti[3])
  {
   gotoxy(1,22);
   printf("Il vincitore delle elezioni Š la Lega Nord      ");
  }
  gotoxy(1,20);
  printf("I seggi sono terminati!\a");
  getchar();
  clrscr();
}