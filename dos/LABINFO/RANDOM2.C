/* File : random2.c
 * Questo file implementa il file random.h
 */

#include <stdio.h>
#include <stdlib.h>
#include "genlib.h"
#include "random2.h"

/* Funzione : int RandomInteger(int inf, int sup)
 * Uso : x = RandomInteger(inf, sup);
 * Restituisce un numero casuale compreso tra il valore di inf e di sup
 */
int RandomInteger2(int inf, int sup)
{
   return((rand() % (sup - inf)) + inf + 1);
}

/* Funzione : double RandomReal2(double inf, double sup)
 * Uso : x = RandomReal2(inf, sup);
 * Restituisce un numero casuale reale compreso tra il valore di inf e il
 * valore di sup
 */
double RandomReal2(double inf, double sup)
{
   double d;

   d = (double) rand() / ((double) RAND_MAX + 1);
   return (inf + d * (sup - inf));
}

/* Funzione : bool RandomChance2(double p)
 * Uso : f = RandomChance(p);
 * Restituisce valore vero con probabilità p
 */
bool RandomChance2(double p)
{
   return (RandomReal2(0, 1) < p);
}