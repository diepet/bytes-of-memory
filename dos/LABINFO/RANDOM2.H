/* File : random2.h
 * Contiene i prototipi di funzioni per la gestione e la creazione di
 * numeri casuali (numeri random)
 */

#include <stdio.h>
#include <stdlib.h>
#include "genlib.h"

#ifndef _random2_h
#define _random2_h

/* Funzione : int RandomInteger(int inf, int sup)
 * Uso : x = RandomInteger(inf, sup);
 * Restituisce un numero casuale compreso tra il valore di inf e di sup
 */
int RandomInteger2(int inf, int sup);

/* Funzione : double RandomReal(double inf, double sup)
 * Uso : x = RandomReal(inf, sup);
 * Restituisce un numero casuale reale compreso tra il valore di inf e il
 * valore di sup
 */
double RandomReal2(double inf, double sup);

/* Funzione : bool RandomChance2(double p)
 * Uso : f = RandomChance2(p);
 * Restituisce valore vero con probabilità p
 */
bool RandomChance2(double p);

#endif