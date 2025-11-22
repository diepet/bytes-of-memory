#ifndef _TABLE_H
#define _TABLE_H

#include "matrix.h"
#include "coordin.h"
#include "piece.h"

const int INCREASE_LEVEL = 10;
const long BASE_SCORE = 100;

const char LEFT_KEY = 'j';
const char RIGHT_KEY = 'l';
const char DOWN_KEY = ' ';
const char LEFT_ROTATE_KEY = 'i';
const char RIGHT_ROTATE_KEY = 'k';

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
	       Matrix<int> table;
	       int screen_x, screen_y;
	       int level;
	       int lines;
	       long score;

	       void CheckRows(void);
};

#endif