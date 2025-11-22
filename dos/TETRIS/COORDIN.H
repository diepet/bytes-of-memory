/*
 * File : Coordin.h
 *
 * Questo file contiene la definizione della semplice classe Coordinate e
 * dei suoi metodi.
 * La classe permette di memorizzare e leggere le coordinate di una matrice.
 */

#ifndef _COORDIN_H
#define _COORDIN_H

#include <iostream.h>

class Coordinate {
public:
	     Coordinate(int row = 0, int col = 0) : r(row), c(col) { }
	     Coordinate(Coordinate &x) : r(x.r), c(x.c) { }
	     int Row(void) const { return r; }
	     Coordinate& Row(int row) { r = row; return *this; }
	     int Column(void) const { return c; }
	     Coordinate& Column(int col) { c = col; return *this; }
	     int operator == (const Coordinate& x) const {
		  return r == x.r && c == x.c;
	     }
	     int operator != (const Coordinate& x) const {
		  return r != x.r && c != x.c;
	     }
	     friend ostream& operator << (ostream& os, const Coordinate& x) {
		    return os << "Row : " << x.r << " - " << "Column : " << x.c;
	     }
protected:
	     int r;
	     int c;
};

#endif
