/* File : quadperf.c
 * Dato in input un numero, il programma scrive se è un quadrato perfetto
 * o meno.
 */

# include <stdio.h>
# include <math.h>
# include "simpio.h"
# include "genlib.h"

/* Prototipi di funzione */
bool Is_Quad_Perf(int n);

main()
{
   int n;

   printf("Calcola se il numero è un quadrato perfetto o meno\n");
   printf("Inserisci un numero : ");
   n = GetInteger();
   if(Is_Quad_Perf(n))
      printf("Il numero inserito è un quadrato perfetto");
   else
      printf("Il numero inserito non è un quadrato perfetto");
}
/* Funzione : bool Is_Quad_Perf(int n)
 * Uso : f = Is_Quad_Perf(int n)
 * Restituisce valore vero se n è un quadrato perfetto
 */
bool Is_Quad_Perf(int n)
{
   int x;

   x = sqrt(n);
   return(sqrt(n) == x);
}