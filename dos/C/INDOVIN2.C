#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main ()
{
 int i,x;
 int min,max;       /* minimo valore,massimo valore */
 int n,t;           /* numero da indovinare,massimo numero di tentativi */
 int rest,cont;     /* contatori dei tentativi restanti,e quelli usati */
 char buffer[100];

 cont = 1;
 min = 1;

 clrscr();
 printf ("INDOVINA IL NUMERO      Versione 2.0      by Diego Pettisani\n\n");
 printf ("Inserisci il numero del valore massimo con cui vuoi giocare (MAX 32767):");
 max = atoi (gets(buffer));
 printf ("Inserisci il numero dei tentativi massimi per indovinare:");
 t = atoi (gets(buffer));
 rest = t;
 randomize();
 n = rand () % max + 1;
 for (i=0; i<t ;i++)
 {
  clrscr();
  printf ("Puoi fare %d tentativi per indovinare il numero estratto\n\n",rest);
  printf ("Indovina il numero che pensi sia stato estratto tra %d e %d:",min,max);
  x = atoi (gets (buffer) );
  if (x < n)
   {
    min = x;
    printf ("\nHai sbagliato,il numero Š troppo piccolo!");
    cont ++;
    rest --;
    getch ();
   }
  if (x > n)
   {
    max = x;
    printf ("\nHai sbagliato il numero Š troppo grande!");
    cont ++;
    rest --;
    getchar ();
   }
  if (x == n)
   {
    if (cont <= 3)
     {
      printf ("\a\n\nSei un genio!\n");
      printf ("Hai indovinato il numero in soli %d tentativi!",cont);
      getch();
      exit(0);
     }
    if (cont <= 6)
     {
      printf ("\a\n\nBravissimo!\n");
      printf ("Hai indovinato il numero in %d tentativi",cont);
      getch();
      exit(0);
     }
    if (cont <= 10)
     {
      printf ("\a\n\nDiscreto,hai indovinato il numero in %d tentativi,\n",cont);
      printf ("ma puoi fare di meglio!");
      getch();
      exit(0);
     }
    if (cont > 10)
     {
      printf ("\a\n\nSei scarso!\n");
      printf ("Hai indovinato il numero in ben %d tentativi!\n",cont);
      printf ("Riprova puoi fare di meglio");
      getch();
      exit(0);
     }
   }
 }
  printf ("\a\n\nHai perso!\n");
  printf ("Il numero da indovinare era %d\n",n);
  printf ("Riprova a giocare perdente!");
  getchar ();
  return (0);
}