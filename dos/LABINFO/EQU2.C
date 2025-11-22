/* File : equ2.c
 * Calcola le radici di una funzione di 2° grado del tipo : ax²+bx+c=0
 */

# include <stdio.h>
# include <math.h>
# include "simpio.h"

/* Prototipi di funzione */
double radice_1(int a, int b, int c);
double radice_2(int a, int b, int c);

main()
{
   int a, b, c;

   printf("Calcola le radici di una funzione di 2° grado del tipo : ax²+bx+c=0\n");

   printf("Inserisci il valore di a : ");
   a = GetInteger();
   printf("Inserisci il valore di b : ");
   b = GetInteger();
   printf("Inserisci il valore di c : ");
   c = GetInteger();

   printf("Le radici sono %g e %g", radice_1(a, b, c), radice_2(a, b, c));
}

/* Funzione : double radice_1(int a, int b, int c);
 * Uso : r1 = radice_1(a, b, c);
 * Restituisce il valore della prima radice di un equazione di 2° grado
 * del tipo ax²+bx+c=0
 */
double radice_1(int a, int b, int c)
{
   return((-b+sqrt((b*b)-(4*a*c)))/(2*a));
}

/* Funzione : double radice_2(int a, int b, int c);
 * Uso : r1 = radice_1(a, b, c);
 * Restituisce il valore della seconda radice di un equazione di 2° grado
 * del tipo ax²+bx+c=0
 */
double radice_2(int a, int b, int c)
{
   return((-b-sqrt((b*b)-(4*a*c)))/(2*a));
}
