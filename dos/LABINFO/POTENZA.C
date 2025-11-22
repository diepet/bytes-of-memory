/* File : potenza.c
 * Calcola la potenza di un numero
 */

# include <stdio.h>
# include "simpio.h"

/* Prototipi di funzione */
int potenza(int n, int k);

main()
{
   int i;

   printf("Numero  Potenza di 2\n");
   for(i=1; i<10; i++)
     printf("%-6d  %d\n", i, potenza(2, i));
}

/* Funzione : int potenza(int n, int k)
 * Uso : p = potenza(n, k)
 * Calcola la potenza di n elevato a k.
 */
int potenza(int n, int k)
{
   int r, i;

   r = 1;
   for(i=1; i<=k; i++)
     r *= n;

   return(r);
}