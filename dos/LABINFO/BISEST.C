/* File : bisest.c
   Dato in input un anno, viene calcolato se l'anno inserito
   è bisestile o meno
*/

# include <stdio.h>
# include "simpio.h"

main()
{
   int anno, anno_bis;

   printf("Inserisci un anno : ");
   anno = GetInteger();
   anno_bis = ((anno % 4 == 0) && (anno % 100 != 0)) || (anno % 400 == 0);
   if(anno_bis)  printf("L' anno è bisestile");
   else  printf("L' anno non è bisestile");
}x
      