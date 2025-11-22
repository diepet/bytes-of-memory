/* file : fatto2.c
 * Calcola il fattoriale utilizzando una funzione ricorsiva */

#include <stdio.h>
#include "simpio.h"

long Fattoriale(int n);

main()
{
   long f;

   printf("Il programma calcola il fattoriale di un numero\n");
   printf("Inserisci il numero di cui vuoi calcolare il fattoriale : ");
   f = Fattoriale(GetLong());
   printf("Il fattoriale è %ld", f);
}

/* Funzione : int Fattoriale (int n)
 * Uso f = Fattoriale(n);
 * Utilizzando una tecnica ricorsiva, la funzione calcola il fattoriale
 */
long Fattoriale(int n)
{

   if(n <= 1) {
      return(1);
   }
   return(n*Fattoriale(n-1));  
}