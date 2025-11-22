/*
 * File : Record.h
 *
 * Questo file contiene la definizione della classe Record.
 * La classe permette di settare il punteggio record di un giocatore e di
 * salvarlo su file. Inoltre permette la lettura da un file di un punteggio
 * record ottenuto da un giocatore.
 */

#ifndef _RECORD_H
#define _RECORD_H

#include <iostream.h>
#include <fstream.h>
#include "sstring.h"

// Lunghezza massimo del nome del giocatore
const int MAX_NAME = 10;

class Record {
public:
	       Record(void) : name(), score(0) { }
	       Record(const string &n, long s) : name(n), score(s) { }
	       Record(const Record &x) : name(x.name), score(x.score) { }
	       string Name (void) const { return name; }
	       Record& Name(const string &n) { name = n; return *this; }
	       long Score(void) const { return score; }
	       Record& Score(long s) { score = s; return *this; }
	       friend ostream& operator << (ostream& os, const Record &x);
	       friend ofstream& operator << (ofstream& os, const Record &x);
	       friend ifstream& operator >> (ifstream& os, Record &x);
protected:
	       string name;
	       long score;
};

#endif