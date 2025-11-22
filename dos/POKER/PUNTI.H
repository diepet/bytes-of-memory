/*
 * File : PUNTI.H
 * Questa interfaccia contiene una serie di funzioni che ci permettono di
 * controllare il punteggio delle carte di un giocatore di poker, se ha
 * la possibilit… di aprire il gioco e di individuare chi ha il punteggio
 * migliore tra due giocatori.
 */

#ifndef _punti_h
#define _punti_h

#include "mazzo.h"

/*
 * TIPO ENUMERATIVO
 * ----------------
 * Definisce un nuovo tipo di dato booleano che pu• assumere solo due
 * valori : TRUE e FALSE.
 */

typedef enum { FALSE, TRUE } bool;

/*
 * TIPO ENUMERATIVO
 * ----------------
 * Questo tipo definisce l'insieme delle possibili combinazioni del poker
 * in ordine di priorit….
 */

typedef enum { P_NIENTE, P_COPPIA, P_DOPPIACOPPIA, P_TRIS, P_SCALA, P_FULL,
	       P_POKER, P_COLORE, P_SCALAREALE } Punti;

/*
 * STRUTTURA Punteggio
 * ---------------
 * Questa struttura contiene il punteggio di un giocatore di poker,
 * rappresentato dalla combinazione di carte (il punto) e dal valore della
 * combinazione (la carta massima).
 * Ad esempio se un giocatore ha una coppia ai Jack (di cuori), il campo
 * punto della struttura assume il valore P_COPPIA, mentre i campi
 * massima.valore e massima.seme assumono rispettivamente i valori JACK e
 * CUORI (definiti nell'interfaccia MAZZO.H).
 */

typedef struct {
		   Punti punto;
		   Carta massima;
	       } Punteggio;

/*
 * Funzione : Coppia
 * Uso : if(Coppia(giocatore, &max))....
 * Se Giocatore ha due carte dello stesso valore la funzione
 * restituisce TRUE e *max contiene il valore e il seme della coppia.
 */

bool Coppia(Carta Giocatore[], Carta *max);

/*
 * Funzione : DoppiaCoppia
 * Uso : if(DoppiaCoppia(giocatore, &max))....
 * Se Giocatore ha due coppie di carte dello stesso valore la funzione
 * restituisce TRUE e *max contiene il valore e il seme della doppia
 * coppia (cioŠ quello della coppia pi— grande).
 */

bool DoppiaCoppia(Carta Giocatore[], Carta *max);

/*
 * Funzione : Tris
 * Uso : if(Tris(giocatore, &max))....
 * Se Giocatore ha tre carte dello stesso valore la funzione
 * restituisce TRUE e *max contiene il valore e il seme del tris.
 */

bool Tris(Carta Giocatore[], Carta *max);

/*
 * Funzione : Scala
 * Uso : if(Scala(giocatore, &max))....
 * Se Giocatore ha cinque carte scalari in ordine crescente (anche di seme
 * diverso) restituisce TRUE e *max contiene il valore e il seme della scala.
 */

bool Scala(Carta Giocatore[], Carta *max);

/*
 * Funzione : Full
 * Uso : if(Full(giocatore, &max))....
 * Se Giocatore ha una coppia e un tris la funzione restituisce TRUE
 * e *max contiene il valore e il seme del full.
 */

bool Full(Carta Giocatore[], Carta *max);

/*
 * Funzione : Poker
 * Uso : if(Poker(giocatore, &max))....
 * Se Giocatore ha quattro carte dello stesso valore la funzione
 * restituisce TRUE e *max contiene il valore e il seme del poker.
 */

bool Poker(Carta Giocatore[], Carta *max);

/*
 * Funzione : Colore
 * Uso : if(Colore(giocatore, &max))....
 * Se Giocatore ha cinque carte dello stesso seme la funzione
 * restituisce TRUE e *max contiene il valore e il seme del colore.
 */

bool Colore(Carta Giocatore[], Carta *max);

/*
 * Funzione : ScalaReale
 * Uso : if(ScalaReale(giocatore, &max))....
 * Se Giocatore ha cinque carte in ordine crescente dello stesso seme
 * restituisce TRUE e *max contiene il valore e il seme della scala reale.
 */

bool ScalaReale(Carta Giocatore[], Carta *max);

/*
 * Funzione : SommaPunti
 * Uso : p = SommaPunti(giocatore);
 * Restituisce il punteggio delle carte di Giocatore.
 */

Punteggio SommaPunti(Carta Giocatore[]);

/*
 * Funzione : Vincitore
 * Uso : if(Vincitore(p_uomo, p_cpu))....
 * La funzione confronta due punteggi e restituisce TRUE se il primo Š
 * pi— grande del secondo altrimenti restituisce FALSE.
 */

bool Vincitore(Punteggio Giocatore1, Punteggio Giocatore2);

/*
 * Funzione : PuoAprire
 * Uso : if(PuoAprire(p, apertura))....
 * Se il punteggio di Giocatore permette l'apertura (per aprire bisogna
 * avere almeno una coppia dal valore di min) la funzione restituisce TRUE.
 */

bool PuoAprire(Punteggio Giocatore, int min);

#endif