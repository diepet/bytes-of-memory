/* File : triang3.c
 * Questo programma dopo aver chiesto in input la dimensione di un 
 * triangolo, lo visualizza con la base in verticale
 */

# include <stdio.h>
# include "simpio.h"

main()
{
   int i, j;
   int dim;

   printf("Inserisci la dimensione del triangolo : ");
   dim = GetInteger();
   for(i=0; i<dim/2; i++)
   {
      for(j=0; j<=i; j++)
	printf("*");
      printf("\n");
   }
   for(i=dim/2; i>=0; i--)
   {
      for(j=0; j<=i; j++)
	printf("*");
      printf("\n");
   }
}