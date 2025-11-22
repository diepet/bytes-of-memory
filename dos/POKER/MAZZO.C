/*
 * File : MAZZO.C
 * Questo file Š l'implementazione dell'interfaccia MAZZO.H
 */

#include <stdlib.h>
#include "mazzo.h"

/*
 * Funzione : InizializzaMazzoPoker
 * La funzione assegna a un vettore di 32 carte tutti i valori possibili per
 * la creazione di un mazzo di carte per giocare a poker.
 */

void InizializzaMazzoPoker(Carta Mazzo[])
{
   int i;
   int valori[8] = { ASSO, 7, 8, 9, 10, JACK, QUEEN, KING };

   for(i=0; i<32; i++) {
      Mazzo[i].valore = valori[i%8];
      Mazzo[i].seme = i / 8;
   }
}

/*
 * Funzione : MischiaMazzo
 * Questa funzione mischia un vettore di n elementi Carta, eseguendo 100
 * operazioni di swap.
 */

void MischiaMazzo(Carta Mazzo[], int n)
{
   Carta temp;
   int a, b;
   int i;

   randomize();
   for(i=0; i<100; i++) {
      a = rand() % n;
      b = rand() % n;
      temp = Mazzo[a];
      Mazzo[a] = Mazzo[b];
      Mazzo[b] = temp;
   }
}

/*
 * Funzione : InizializzaGiocatore
 * La funzione crea un nuovo giocatore ponendo i valori delle n carte del
 * giocatore uguali a 0
 */

void InizializzaGiocatore(Carta Giocatore[], int n)
{
    int i;

    for(i=0; i<n; i++)  Giocatore[i].valore = 0;
}

/*
 * Funzione : DaiCarte
 * La funzione distribuisce da un mazzo n carte a un giocatore, poichŠ i
 * mazzi vengono gestite come stack bisogna passare alla funzione l'indirizzo
 * dell'indice del mazzo.
 * Per la distribuzione delle carte, la funzione cerca sequenzialmente nel
 * vettore del giocatore gli elementi Carta che hanno il valore uguale a 0,
 * e li sostituisce con le carte prelevate dal mazzo. Per questo motivo
 * bisogna sempre utilizzare la funzione InizializzaGiocatore (oppure porre
 * direttamente uguali a 0 i valori delle carte che dobbiamo cambiare) prima
 * di utilizzare questa funzione. Dopo aver distribuito le carte le ordina.
 */

void DaiCarte(Carta Mazzo[], Carta Giocatore[], int n, int *top)
{
    int i, j = 0;

    for(i=0; i<n; i++) {
	while(Giocatore[j].valore != 0) j++;
	Giocatore[j] = Mazzo[(*top)--];
    }
}

/*
 * Funzione : OrdinaCarte
 * Questa funzione ordina un vettore di n elementi Carta, utilizzando
 * l'algoritmo per inserzione. La funzione ordina sia per seme che per
 * valore, ordinando prima le carte in maniera decrescente secondo il seme e
 * poi ordinando in maniera crescente per il valore.
 */

void OrdinaCarte(Carta Giocatore[], int n)
{
    int i, j;
    Carta prossimo;

    for(i=1; i<n; i++) {  /* ordinamento per inserzione in base al seme */
	prossimo = Giocatore[i];
	for(j=i-1; j>=0 && prossimo.seme > Giocatore[j].seme; j--)
	      Giocatore[j+1] = Giocatore[j];
	Giocatore[j+1] = prossimo;
    }

    for(i=1; i<n; i++) {  /* ordinamento per inserzione in base al valore */
	prossimo = Giocatore[i];
	for(j=i-1; j>=0 && prossimo.valore < Giocatore[j].valore; j--)
	      Giocatore[j+1] = Giocatore[j];
	Giocatore[j+1] = prossimo;
    }
}