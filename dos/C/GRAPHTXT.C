/*
   Dopo aver creato casualmente i valori delle temperature di un giorno,
   il programma realizza un grafico in modalit… testo

			  Programma realizzato da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

main()
 {
  int i, j;
  int temp[24];	  /* contiene i valori delle temperature in un giorno */
  float um;	  /* unita di misura del grafico */
  int x;	  /* coordinata y dell'asse x */

  clrscr();

  randomize();
  for(i=0; i<24; i++)
   {
     temp[i] = (rand() % 76) - 20;  /* numeri casuali tra -20 e 55 */
     printf("Temperatura alla %dø ora:%d\n", i+1, temp[i]);
   }
  printf("Premi un tasto per visualizzare il grafico");
  getch();

  um = 75 / 25;	 /* (numero dei valori delle temperature / numero righe) */
  x = 55 / um;
  clrscr();
  printf("^");
  for(i=2; i<=25; i++) {  gotoxy(1, i);  printf("³"); }
  gotoxy(1, x);  /* posizione 0 dell'asse x */
  printf("Ã");
  for(i=1; i<=78; i++)  printf("Ä");
  printf(">");

  for(i=0; i<24; i++)
   {
    if(temp[i] >= 0)
      for(j=0; j<temp[i]/um; j++)
	{
	 gotoxy((i+1)*3, x-j);
	 printf("Û");
	}
    else
      for(j=0; j>temp[i]/um; j--)
	{
	 gotoxy((i+1)*3, x-j);
	 printf("Û");
	}
   }

  getch();
 }