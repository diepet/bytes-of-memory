/* File : media.c
   Questo programma calcola la media dei valori inseriti
   dall'utente
*/

# include <stdio.h>
# include "simpio.h"

main()
{
   int n, somma, num;
   double media;

   printf("Inserisci i valori che desideri fare la media\n");
   printf("Inserisci -1 per smettere\n");

   num = 0;
   somma = 0;
   while(TRUE) {
      printf("Inserisci un numero : ");
      n = GetInteger();
      if(n == -1) break;
      somma += n;
      num ++;
   }

   media = (double) somma / num;
   printf("La media dei valori è %g", media);
}