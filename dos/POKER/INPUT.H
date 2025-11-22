/*
 * File : INPUT.H
 * Questa interfaccia ci fornisce delle funzioni che ci permettono
 * l'inserimento di stringhe e di valori interi in modalitÖ grafica, e
 * di caratteri scelti fra un insieme.
 */

#ifndef _input_h
#define _input_h

#include "punti.h"

/*
 * COSTANTI
 * --------
 * Queste costanti indicano il valore ASCII dei tasti : esc, invio,
 * back-space (per cancellare le lettere), freccia a sinistra e freccia
 * a destra.
 */

#define ESC 27
#define INVIO 13
#define BACKSPACE 8
#define LEFT 75
#define RIGHT 77

/*
 * Funzione : InserisciNome
 * Uso : if(InserisciNome(x, y, string, n))....
 * Questa funzione ci permettere di inserire una stringa di al massimo n
 * caratteri alla posizione x, y in modalitÖ grafica.
 * Se la stringa viene inserita (cioä se premiamo il tasto INVIO dopo aver
 * digitato la stringa) la funzione restituisce valore TRUE altrimenti se
 * viene scelto di non inserirla pió (cioä se premiamo il tasto ESC mentre
 * digitiamo la stringa) restituisce FALSE.
 */

bool InserisciNome(int x, int y, char string[], int n);

/*
 * Funzione : InserisciNumero
 * Uso : num = InserisciNumero(x, y, min, max, passo);
 * Questa funzione ci permettere di inserire un numero compreso tra
 * min e max alla posizione x, y in modalitÖ grafica.
 * Il numero viene inserito utilizzando le freccie direzionali e durante la
 * scelta viene incrementato o decrementato del valore di passo.
 * Se il numero viene inserito (cioä se premiamo il tasto INVIO dopo aver
 * scelto il numero) la funzione restituisce il suo valore altrimenti se
 * viene scelto di non inserirlo pió (cioä se premiamo il tasto ESC mentre
 * scegliamo il numero) restituisce 0.
 */

int InserisciNumero(int x, int y, int min, int max, int passo);


/*
 * Funzione : PremiTasto
 * Uso : ch = PremiTasto('A', 'Z');
 * Questa funzione restituisce un carattere battuto da tastiera che sia
 * compreso tra inf e sup.
 */

char PremiTasto(char inf, char sup);

#endif