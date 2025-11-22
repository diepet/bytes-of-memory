/*
   VOTI Ver 2.0
   Realizzato da Diego Pettisani - 1995
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main()
{
   char buffer[300];
   int seggi[100];
   struct def_part
   {
    char partiti[11][30];
    long voti[11];
   };
   struct def_part partiti;
   long x;
   int i,j,y;
   int max;
   int m,n;               /* totale seggi,totale partiti */
   int seggcont;          /* contatore dei seggi pervenuti */

   for (i=0; i<10; i++)  partiti.voti[i] = 0;

   clrscr();
   textcolor(7);
   printf("\n\n\n\n\t   * Programma per la gestione di un centro elettorale *");
   printf("\n\n\t\t\t\tversione 2.2 ");
   gotoxy(1,24);
   printf("Premi un tasto per continuare\a");
   getch();

   clrscr();
   gotoxy (1,24);
   printf ("Se desideri uscire dal programma inserisci il numero 0");
   gotoxy (1,1);
   printf ("Inserisci il numero dei partiti partecipanti alle elezioni (MAX 10):");
   n = atoi (gets (buffer));
   if(n > 10)
    {
     clrscr ();
     printf ("Devi inserire un numero compreso tra 1 e 10\a");
     getchar ();
     return (0);
    }
   if(n == 0) return (0);
   if(n <= 10)
   {
    for (i=1; i<=n; i++)
    {
     printf("Inserisci il %dø partito (MAX 20 caratteri):",i);
     gets (partiti.partiti[i]);
    }
    for (i=1; i<=n; i++) partiti.voti[i] = 0;
    printf("Inserisci il numero dei seggi(MAX 100):");
    m = atoi (gets (buffer));
    if(m > 100)
    {
     clrscr ();
     printf ("Devi inserire un numero compreso tra 1 e 100\a");
     getchar ();
     return (0);
    }
    if(m == 0) return(0);
    if(m <= 100)
    {
     for (i=1; i<=m; i++) seggi[i] = 0;
     seggcont = 0;
    }
   }
   clrscr ();
   printf("PARTITI              VOTI          TOTALE VOTI \n");
   printf("                                  ÉÍÍÍÍÍÍÍÍÍÍÍ»");

   for (i=1; i<=n; i++)
   {
    textcolor(i);
    cprintf("\r\n%s",partiti.partiti[i]);
   }
   for (i=3; i<=n+2; i++)
   {
    gotoxy (21,i);
    printf(":");
   }
   for (i=3; i<n+3; i++)
   {
    gotoxy (35,i);
    printf ("º");
    gotoxy (47,i);
    printf ("º");
   }
   gotoxy (35,n+3);
   printf ("ÈÍÍÍÍÍÍÍÍÍÍÍ¼");

   gotoxy (1,24);
   printf ("Se desideri uscire dal programma inserisci il numero 0");
   gotoxy (54,3);
   printf ("Totale seggi:%d",m);
   gotoxy (54,4);
   printf ("Seggi pervenuti:");

   for(i=1; i<m+1; i++)
   while (seggi[i] != 1)
   {
    gotoxy (1,23);
    gotoxy (32,22);
    printf ("     ");
    gotoxy (1,22);
    printf ("Inserisci il numero del seggio:");
    x=atoi (gets (buffer));

    if(x == 0) { clrscr (); return (0); }

    if(x > m) printf("Il seggio non esiste!                   \a");

    if(x <= m)
     {
      if(seggi[x] == 0)
       {
	printf ("						");
	for (j=3; j<n+3; j++)
	{
	 gotoxy (22,j);
	 printf ("          ");
	}
	seggcont ++;
	seggi[x] = 1;
	for(j=1; j<=n; j++)
	{
	 textcolor(j);
	 gotoxy (22,j+2);
	 x=atol (cgets (buffer));
	 partiti.voti[j] = partiti.voti[j] + x;
	 gotoxy (39,j+2);
	 cprintf ("%ld",partiti.voti[j]);
	}
	gotoxy (70,4);
	printf ("%d  ",seggcont);
       }
      else
       printf ("Il seggio Š gi… stato inserito!\a");
     }
   }
  gotoxy (1,18);
  printf ("I seggi sono terminati!");
  x = 1;
  for (i=1; i<=n ;i++)
  {
   if (partiti.voti[i] > x)
   {
    x = partiti.voti[i];
    max = i;
   }
  }
  gotoxy(1,19);
  printf("Il vincitore Š ");
  textcolor(max+128);
  cprintf("%s\a",partiti.partiti[max]);
  getchar ();
  textcolor(7);
  clrscr ();
}