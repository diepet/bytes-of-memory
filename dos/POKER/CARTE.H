/*
 * File : CARTE.H
 * Questa interfaccia fornisce una serie di funzioni grafiche che ci
 * permettono la visualizzazione delle carte da gioco sullo schermo.
 */

#ifndef _carte_h
#define _carte_h

#include "mazzo.h"

/*
 * COSTANTI
 * --------
 * Indicano il colore del bordo della carta e dello sfondo della carta
 */

#define BORDO_CARTA 12
#define SFONDO_CARTA 15

/*
 * Funzione : InizializzaGraficaGioco
 * Uso : InizializzaGraficaGioco();
 * Questa funzione inizializza lo schermo in una modalit… grafica di 640*480
 * pixel. In caso di errore esce dal programma con un messaggio di errore.
 */

void InizializzaGraficaGioco(void);

/*
 * Funzione : StampaCarta
 * Uso : StampaCarta(x, y, c);
 * Questa funzione visualizza sullo schermo una carta (di dimensione 110*160
 * pixel) alla posizione (x, y).
 */

void StampaCarta(int x, int y, Carta c);

/*
 * Funzione : StampaCartaCopertaUomo
 * Uso : StampaCartaCopertaUomo(x, y);
 * Questa funzione visualizza sullo schermo una carta coperta (di dimensione
 * 110*160 pixel) alla posizione (x, y).
 */

void StampaCartaCopertaUomo(int x, int y);

/*
 * Funzione : StampaCartaCopertaCpu
 * Uso : StampaCartaCopertaCpu(x, y);
 * Questa funzione visualizza sullo schermo una carta coperta (di dimensione
 * 45*55 pixel) alla posizione (x, y).
 */

void StampaCartaCopertaCpu(int x, int y);

/*
 * Funzione : StampaSeme
 * Uso : StampaSeme(x, y, CUORI);
 * Questa funzione visualizza sullo schermo un seme alla posizione (x, y).
 * Il seme Š racchiuso in un rettangolo di 16*16 pixel.
 */

void StampaSeme(int x, int y, int seme);

/*
 * Funzione : StampaJack
 * Uso : StampaJack(x, y);
 * Questa funzione visualizza sullo schermo il viso del fante alla posizione
 * (x, y).
 */

void StampaJack(int x, int y);

/*
 * Funzione : StampaQueen
 * Uso : StampaQueen(x, y);
 * Questa funzione visualizza sullo schermo il viso della regina alla
 * posizione (x, y).
 */

void StampaQueen(int x, int y);

/*
 * Funzione : StampaKing
 * Uso : StampaKing(x, y);
 * Questa funzione visualizza sullo schermo il viso del re alla posizione
 * (x, y).
 */

void StampaKing(int x, int y);

#endif