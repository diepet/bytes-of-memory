/*
 * File : GRAFICA.H
 * Questa intefaccia contiene tutte le funzioni grafiche per costruire le
 * varie schermate del programma CONTO
 */

#ifndef _grafica_h
#define _grafica_h

/*
 * Funzione : InizializzaGrafica
 * Uso : InizializzaGrafica();
 * Questa funzione inizializza la grafica del programma, se non trova il
 * file EGAVGA.BGI nella directory corrente allora dar… un messaggio
 * d'errore e terminer… il programma.
 */

void InizializzaGrafica(void);

/*
 * Funzione : Menu
 * Uso : Menu();
 * La funzione stampa il men— principale del programma.
 */

void Menu(void);

/*
 * Funzione : InserisciSoldi
 * Uso : soldi = InserisciSoldi();
 * La funzione restituisce il numero di soldi battuti dall'utente.
 */

long InserisciSoldi(void);

/*
 * Funzione : Titolo
 * Uso : Titolo("Benvenuto !");
 * La funzione stampa un titolo su un quadrato in alto allo schermo.
 */

void Titolo(char *str);

/*
 * Funzione : Finestrina
 * Uso : Finestrina(x, y, 10);
 * La funzione stampa una finestrina in cui battere un certo numero di
 * caratteri. La finestrina viene stampata alla posizione x,y ed Š grande
 * numcar caratteri neri.
 */

void Finestrina(int x, int y, int numcar);

/*
 * Funzione : StampaScheda
 * Uso : StampaScheda();
 * La funzione stampa la scheda che contiene tutti i dati di un cliente.
 */

void StampaScheda(void);

#endif