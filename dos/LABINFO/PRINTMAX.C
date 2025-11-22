/* File : printmax.c
   Questo programma riceve in input valori interi fino al valore
   sentinella 0. Infine visualizza sullo schermo il numero
   massimo inserito
*/

# include <stdio.h>
# include "simpio.h"

main()
{
   int max, inp;

   max = 0;
   printf("Inserisci numeri interi (0 per smettere)\n");
   while(TRUE) {
      printf("Inserisci un numero : ");
      inp = GetInteger();
      if(inp > max)  max = inp;
      if(inp == 0) break;
   }
   printf("Il valore massimo inserito è %d", max);
}