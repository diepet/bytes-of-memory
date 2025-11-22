/*
 * File : Table.h
 *
 * Questo file contiene la definizione della classe Table.
 * La classe permette di gestire un tavolo del gioco del tetris con tutte
 * le operazioni possibili, memorizzando anche il punteggio, le linee
 * cancellate e il livello del gioco.
 */

#ifndef _TABLE_H
#define _TABLE_H

#include "Matrix.h"
#include "Coordin.h"
#include "Piece.h"

// Indica ogni quante linee cancellate bisogna incrementare di livello
const int INCREASE_LEVEL = 10;

// Indica quale Š il punteggio base ottenibile cancellando un unica linea
const long BASE_SCORE = 100;

// Indica i tasti con cui giocare
const char LEFT_KEY = 'j';
const char RIGHT_KEY = 'l';
const char DOWN_KEY = ' ';
const char LEFT_ROTATE_KEY = 'i';
const char RIGHT_ROTATE_KEY = 'k';

// Indica la frequenza iniziale del gioco e di quanto decrementare la
// frequenza una volta incrementato di livello.
const double INIT_FREQ = 1.500;
const double STEP_FREQ = 0.075;

class Table {
public:
	       Table(void) : table(), level(1), lines(0), score(0) { }
	       Table(int r, int c, int x = 1, int y = 1);
	       Table(const Table &t) : table(t.table), level(t.level),
				       lines(t.lines), score(t.score) { }
	       const Table& Show(void) const;
	       Table& InsertPiece(const Piece &p, int r, int c);
	       Table& DeletePiece(const Piece &p, int r, int c);
	       int ThrowPiece(Piece &p);
	       int Level(void) const { return level; }
	       int Lines(void) const { return lines; }
	       long Score(void) const { return score; }
	       Table& Reset(void);
protected:
	       Matrix<int> table;   // Matrice rappresentante il tavolo
	       int screen_x, screen_y; // Posizione sullo schermo del tavolo
	       int level;  // Livello
	       int lines;  // Linee cancellate
	       long score; // Punteggio

	       void CheckRows(void);
};

#endif