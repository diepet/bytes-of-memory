/*
 * File : GRAFICA.H
 * Questa interfaccia contiene le funzioni grafiche dell'intero gioco POKER.
 */

#ifndef _grafica_h
#define _grafica_h

#include "mazzo.h"

/*
 * Funzione : Istruzioni
 * Uso : Istruzioni();
 * Questa funzione stampa le istruzioni contenute nel file REGOLE.TXT .
 */

void Istruzioni(void);

/*
 * Funzione : StampaTavolo
 * Uso : StampaTavolo();
 * Visualizza il tavolo da gioco.
 */

void StampaTavolo(void);

/*
 * Funzione : StampaSacco
 * Uso : StampaSacco();
 * Visualizza il sacco al centro del tavolo da gioco.
 */

void StampaSacco(void);

/*
 * Funzione : StampaInfoGiocatori
 * Uso : StampaInfoGiocatori(nome, uomo, cpu, piatto);
 * Visualizza le informazioni riguardante i giocatori.
 * La stringa nome[] contiene il nome del giocatore umano, soldi_uomo
 * contiene la quantit… di denaro del giocatore umano, soldi_cpu quella
 * del giocatore guidato dal computer, piatto quella del piatto.
 */

void StampaInfoGiocatori(char nome[], int soldi_uomo, int soldi_cpu, int piatto);

/*
 * Funzione : StampaInfoGiocatori
 * Uso : StampaMessaggio("Cambio 2 carte");
 * Visualizza un messaggio in una finestra.
 */

void StampaMessaggio(char msg[]);

/*
 * Funzione : StampaFinestraInput
 * Uso : StampaFinestraInput();
 * Visualizza la finestrina in cui appare il rilancio da inserire.
 */

void StampaFinestraInput(void);

/*
 * Funzione : CancellaFinestraInput
 * Uso : CancellaFinestraInput();
 * Cancella la finestrina in cui appare il rilancio da inserire.
 */

void CancellaFinestraInput(void);

/*
 * Funzione : StampaSoldi
 * Uso : StampaSoldi(n);
 * Visualizza n monetine cadere dall'alto nel centro del sacco.
 */

void StampaSoldi(int n);

/*
 * Funzione : StampaMenu
 * Uso : StampaMenu();
 * Visualizza il men— principale del gioco.
 */

void StampaMenu(void);

/*
 * Funzione : StampaFinestra
 * Uso : StampaFinestra();
 * Visualizza la finestra in cui inseriamo il nome del giocatore.
 */

void StampaFinestra(void);

/*
 * Funzione : StampaMessaggioFinestra
 * Uso : StampaMessaggioFinestra();
 * Visualizza il messaggio di inserimento di quanti soldi vogliamo iniziare
 * a giocare.
 */

void StampaMessaggioFinestra(void);

/*
 * Funzione : StampaMessaggioSconfitta
 * Uso : StampaMessaggioSconfitta();
 * Visualizza il messaggio finale nel caso in cui il giocatore umano perde
 * tutti i soldi.
 */

void StampaMessaggioSconfitta(void);

/*
 * Funzione : StampaMessaggioVittoria
 * Uso : StampaMessaggioVittoria();
 * Visualizza il messaggio finale nel caso in cui il computer perde tutti
 * i soldi.
 */

void StampaMessaggioVittoria(void);

/*
 * Funzione : CambiaCarte
 * Uso : n = CambiaCarte(uomo);
 * Questa funzione permette al giocatore umano di scegliere quali carte
 * cambiare e restituisce il numero di carte cambiate. Le carte che vengono
 * girate sullo schermo sono quelle che cambiamo.
 */

int CambiaCarte(Carta Giocatore[]);

#endif