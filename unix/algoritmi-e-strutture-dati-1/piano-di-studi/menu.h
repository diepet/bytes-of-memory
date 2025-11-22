/*
 * File : Menu.h
 *
 * Questa interfaccia permette l'utilizzo della classe Menu.
 * Questa classe permette di gestire finestre contenti voci di un menu.
 * Tramite questa classe possiamo elencare, numerare, scegliere una o pi—
 * voci di un menu.
 */

#ifndef _MENU_H
#define _MENU_H


#include "LEDA/string.h"

/* Coordinate massime di un menu */
const int X_MIN = 1;
const int X_MAX = 80;
const int Y_MIN = 1;
const int Y_MAX = 24;

class Menu {
public:
             /* METODI DI GESTIONE */
	     Menu() : x1(0), y1(0), x2(0), y2(0), titolo(), voci(0),
		      n_voci(0), visibile(FALSE)
	     { titolo[0] = '\0'; }
	     Menu(short, short, short, short, string, string *, int,
		  bool = FALSE);
	     Menu(const Menu &);
	     ~Menu(void) { delete voci; }
	     Menu& Init(short, short, short, short, string, string *,
			int, bool = FALSE);

             /* METODI DI REALIZZAZIONE */
	     Menu& Visualizza(void);
	     Menu& Cancella(void);
	     const Menu& Messaggio(string msg) const;
	     int FaiScelta(string msg) const;
	     const Menu& StampaVociNumerate(unsigned int spazio = 1) const;
	     const Menu& ElencaVoci(void) const;
	     bool *SelezionaVoci(int, int &) const;
private:
             /* MEMBRI */
	     short x1, y1, x2, y2; // coordinate finestra del menu
	     string titolo; // titolo del finestra del menu
	     string *voci;  // vettore contenente le voci del menu
	     int n_voci;    // numero delle voci del menu
	     bool visibile; // indica se un menu e' visibile o meno
             
             /* METODI DI SUPPORTO */
	     void StampaTitolo(void) const;
	     void StampaVoci(int inf, int sup) const;
	     const Menu& StampaVociNumerate(int inf, int sup, bool *) const;
	     void CancellaScritte(void) const;
	     void CancellaScritteInferiori(void) const;
};

// La funzione legge un intero da tastiera alla posizione x, y
// e lo restituisce
int GetInteger(int x, int y);

// La funzione legge una stringa senza spazi alla posizione x, y di
// al piu' max carattereti e la restituisce
string GetFile(int x, int y, int max);

#endif
