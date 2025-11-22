/*
 * File : Piece.h
 *
 * Questo file contiene le definizioni della classe astratta Piece, e delle
 * sue classi derivate.
 * La classe astratta Piece gestisce tutte le operazioni che si possono
 * effettuare su un pezzo del gioco, come rotazioni, spostamenti, ecc.
 * Da essa sono state derivate tutte le classi che rappresentano i pezzi
 * del gioco del tetris.
 */

#ifndef _PIECE_H
#define _PIECE_H

#include "Coordin.h"
#include "Matrix.h"

// Insieme delle possibili rotazioni di un pezzo
enum Rotation { LEFT_ROTATE, RIGHT_ROTATE };
// Insieme dei possibili spostamenti di un pezzo
enum Movement { LEFT_MOVE, RIGHT_MOVE, DOWN_MOVE };

// Indica la posizione iniziale di un pezzo
const int INIT_POS = 0;
// Numero dei pezzi del gioco
const int NUMBER_OF_PIECES = 7;

// Caratteri ognuno rappresentante un pezzo
const char CHAR_PIECEL = '*';
const char CHAR_PIECEJ = '+';
const char CHAR_PIECET = '#';
const char CHAR_PIECES = '@';
const char CHAR_PIECEZ = '';
const char CHAR_PIECEI = 'o';
const char CHAR_PIECEO = 'x';

class Piece {
public:
	      friend class Table;
	      Piece(int n_sq, int n_pos, int i_row, int i_space, char ch);
	      Piece(const Piece &x) : positions(x.positions),
				      n_squares(x.n_squares),
				      n_positions(x.n_positions),
				      init_row(x.init_row),
				      init_space(x.init_space),
				      current_pos(x.current_pos) { }
	      virtual int IsRotatable(Rotation rot, const Matrix<int> &table,
				    int r, int c) const = 0;
	      virtual int IsMovable(Movement mov, const Matrix<int> &table,
				    int r, int c) const = 0;
	      Piece& Rotate(Rotation r);
	      const Piece& Draw(int x, int y) const;
	      const Piece& Erase(int x, int y) const;
	      int NumberSquares(void) const { return n_squares; }
	      int NumberPositions(void) const { return n_positions; }
	      int InitRow(void) const { return init_row; }
protected:
	      Matrix<Coordinate> positions; // Contiene i tratti del pezzo in tutte le sue posizioni
	      int n_squares;   // Numero dei quadrati del pezzo
	      int n_positions; // Numero delle posizioni del pezzo
	      int init_row;    // Riga iniziale quando lanciato il pezzo
	      int init_space;  // Spazio iniziale con cui centrare il pezzo quando lanciato
	      char isA;        // Caratterizza il pezzo
	      int current_pos; // Posizione corrente del pezzo
	      virtual void BuildMatrix(void) = 0;
};

//     *
// * * *
class PieceL : public Piece {
public:
	      PieceL(void) : Piece(4, 4, 2, 3, CHAR_PIECEL) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

// *
// * * *
class PieceJ : public Piece {
public:
	      PieceJ(void) : Piece(4, 4, 2, 3, CHAR_PIECEJ) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

//   *
// * * *
class PieceT : public Piece {
public:
	      PieceT(void) : Piece(4, 4, 2, 1, CHAR_PIECET) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

//   * *
// * *
class PieceS : public Piece {
public:
	      PieceS(void) : Piece(4, 2, 1, 3, CHAR_PIECES) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

// * *
//   * *
class PieceZ : public Piece {
public:
	      PieceZ(void) : Piece(4, 2, 1, 3, CHAR_PIECEZ) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

// * * * *
class PieceI : public Piece {
public:
	      PieceI(void) : Piece(4, 2, 1, 4, CHAR_PIECEI) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};

// * *
// * *
class PieceO : public Piece {
public:
	      PieceO(void) : Piece(4, 1, 2, 2, CHAR_PIECEO) { BuildMatrix(); }
	      int IsRotatable(Rotation rot, const Matrix<int> &table,
			      int r, int c) const;
	      int IsMovable(Movement mov, const Matrix<int> &table,
			    int r, int c) const;
protected:
	      void BuildMatrix(void);
};


/*
 * Funzione : GetRandomPiece
 * Restituisce un puntatore ad un pezzo casuale allocato dinamicamente.
 */

Piece* GetRandomPiece(void);

#endif