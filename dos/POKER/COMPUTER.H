/*
 * File : COMPUTER.H
 * Questa interfaccia fornisce una serie di funzioni che gestiscono il
 * comportamento di uno o pió giocatori guidati dal computer.
 */

#ifndef _computer_h
#define _computer_h

#include "mazzo.h"
#include "punti.h"

/*
 * COSTANTE
 * --------
 * Indica la massima puntata ammessa.
 */

#define MAX_PUNTATA 250

/*
 * TIPO ENUMERATIVO
 * ----------------
 * Questo tipo definisce le possibili proposte del computer durante il corso
 * della partita.
 */

typedef enum { RILANCIO, CHIP, PAROLA, VEDO, PASSO } Proposta;

/*
 * Funzione : DecidiApertura
 * Uso : apertura = DecidiApertura(giocatore, bluff);
 * Questa funzione restituisce il valore dell'apertura del computer.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

int DecidiApertura(Punteggio Giocatore, bool bluff);

/*
 * Funzione : CambiaCarteComputer
 * Uso : num = CambiaCarteComputer(giocatore, bluff);
 * Questa funzione cambia le carte del computer e ne restituisce il numero.
 * Giocatore contiene le carte del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

int CambiaCarteComputer(Carta Giocatore[], bool bluff);

/*
 * Funzione : QuattroQuintiColore
 * Uso : seme = QuattroQuintiColore(giocatore);
 * Questa funzione controlla se Giocatore ha quattro quinti di colore;
 * se sç restituisce il valore del seme delle quattro carte altrimenti
 * restituisce -1.
 */

int QuattroQuintiColore(Carta Giocatore[]);

/*
 * Funzione : QuattroQuintiScala
 * Uso : if(QuattroQuintiScala(giocatore))....
 * Questa funzione restituisce valore TRUE se Giocatore ha quattro quinti
 * di scala, altrimenti FALSE.
 */

bool QuattroQuintiScala(Carta Giocatore[]);

/*
 * Funzione : RilancioComputer
 * Uso : num = RilancioComputer(giocatore, bluff);
 * Questa funzione restituisce la quantitÖ di denaro che il computer vuole
 * rilanciare.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

int RilancioComputer(Punteggio Giocatore, bool bluff);

/*
 * Funzione : DecisioneInizialeCpu
 * Uso : switch(DecisioneInizialeCpu(giocatore, bluff))....
 * Questa funzione restituisce la scelta iniziale del computer (dopo aver
 * cambiato le carte) di Giocatore. Le possibili scelte sono:
 * RILANCIO, CHIP, PAROLA.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

Proposta DecisioneInizialeCpu(Punteggio Giocatore, bool bluff);

/*
 * Funzione : DecisioneCpu
 * Uso : switch(DecisioneCpu(giocatore, bluff, piatto))....
 * Questa funzione restituisce la scelta del computer (durante la fase di
 * rilancio). Le possibili scelte sono:
 * RILANCIO, VEDO, PASSO.
 * Alla funzione dobbiamo passare il valore del piatto.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

Proposta DecisioneCpu(Punteggio Giocatore, bool bluff, int piatto);

/*
 * Funzione : RispondeParolaCpu
 * Uso : if(RispondeParolaCpu(giocatore, bluff))....
 * Questa funzione decide se rispondere o meno alla 'Parola' di un altro
 * giocatore.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

bool RispondeParolaCpu(Punteggio Giocatore, bool bluff);

/*
 * Funzione : RispondeChipCpu
 * Uso : if(RispondeChipCpu(giocatore, bluff))....
 * Questa funzione decide se rispondere o meno al 'Chip' di un altro
 * giocatore.
 * Giocatore contiene il punteggio del giocatore guidato dal computer.
 * Nel caso in cui si decide di fare il bluff dobbiamo passare alla
 * variabile bluff valore TRUE.
 */

bool RispondeChipCpu(Punteggio Giocatore, bool bluff);

#endif