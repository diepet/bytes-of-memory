/*
 * File : MAZZO.H
 * Questa interfaccia permette la gestione di pi— mazzi di carte e delle
 * carte di pi— giocatori, permettendo di eseguire le semplici operazioni
 * che riguardano un gioco di carte, come mischiare un mazzo di carte,
 * distribuire le carte, ecc.
 */

#ifndef _mazzo_h
#define _mazzo_h

/*
 * COSTANTI
 * --------
 * Queste costanti indicano il valore e quindi la priorit… dei semi delle
 * carte e dell'asso.
 */

#define CUORI 3
#define QUADRI 2
#define FIORI 1
#define PICCHE 0

#define JACK 11
#define QUEEN 12
#define KING 13
#define ASSO 14

/*
 * STRUTTURA Carta
 * ---------------
 * Questa struttura contiene il valore e il seme di una carta.
 */

typedef struct {
		 int valore;
		 int seme;
	       } Carta;

/*
 * Funzione : InizializzaMazzoPoker
 * Uso : InizializzaMazzoPoker(mazzo);
 * Dato un vettore di almeno 32 elementi Carta, questa funzione crea un mazzo
 * di carte per giocare a poker.
 * Nota : PoichŠ il mazzo di carte viene gestito come uno stack, bisogna
 * dichiarare nel programma principale una variabile intera che indica
 * l'indice del mazzo e porla inizialmente uguale a 31.
 */

void InizializzaMazzoPoker(Carta Mazzo[]);

/*
 * Funzione : MischiaMazzo
 * Uso : MischiaMazzo(mazzo, n);
 * Questa funzione mischia un mazzo di n carte.
 */

void MischiaMazzo(Carta Mazzo[], int n);

/*
 * Funzione : InizializzaGiocatore
 * Uso : InizializzaGiocatore(giocatore, n);
 * Questa funzione crea un nuovo giocatore a cui saranno distribuite n carte.
 * Nota : Bisogna sempre chiamare questa funzione prima di distribuire le
 *        carte.
 */

void InizializzaGiocatore(Carta Giocatore[], int n);

/*
 * Funzione : DaiCarte
 * Uso : DaiCarte(mazzo, giocatore, n, &top);
 * Questa funzione distribuisce n carte da un mazzo a un giocatore. Bisogna
 * passare anche l'indirizzo dell'indice del mazzo.
 * Prima di dare le carte bisogna porre a 0 il valore delle carte che
 * vogliamo cambiare.
 */

void DaiCarte(Carta Mazzo[], Carta Giocatore[], int n, int *top);

/* Funzione : OrdinaCarte
 * Uso : OrdinaCarte(giocatore, n);
 * Questa funzione ordina un vettore di n carte, secondo il seme e il valore.
 */

void OrdinaCarte(Carta Giocatore[], int n);

#endif