/*
 * File : Piece.cpp
 *
 * Questo file contiene le definizioni dei metodi della classe astratta
 * Piece e delle sue classi derivate, e le definizioni delle funzioni
 * dichiarati in Piece.h
 */

#include "GrapText.h"
#include "Random.h"
#include "Piece.h"
#include "Matrix.h"
#include "Coordin.h"


// Costruttore di Piece : vanno passati il numero dei quadrati del pezzo,
// il numero delle posizioni, la riga iniziale in un matrice rappresentante
// un tavolo, lo spazio iniziale con cui centrare il pezzo nel tavolo quando
// esso viene lanciato, e il carattere che lo caratterizza.
Piece::Piece(int n_sq, int n_pos, int i_row, int i_space, char ch) :
positions(n_pos, n_sq), n_squares(n_sq), n_positions(n_pos),
init_row(i_row), init_space(i_space), isA(ch), current_pos(INIT_POS)
{

}

// Ruota un pezzo indicato da r
Piece& Piece::Rotate(Rotation r)
{
     if(r == RIGHT_ROTATE)
	 current_pos = (current_pos + 1) % n_positions;
     else {
	   current_pos--;
	   if(current_pos < 0) current_pos = n_positions - 1;
     }
     return *this;
}

// Disegna un pezzo a video. Le coordinate x e y sono quelle dell'hot-spot
// sullo schermo.
const Piece& Piece::Draw(int x, int y) const
{
     int current = current_pos;
     for(int i=0; i<n_squares; i++) {
	Gotoxy(x + positions(current, i).Column() * 2,
	       y + positions(current, i).Row());
	cout << isA;
     }
     return *this;
}

// Cancella un pezzo a video. Le coordinate x e y sono quelle dell'hot-spot
// sullo schermo.
const Piece& Piece::Erase(int x, int y) const
{
     int current = current_pos;
     for(int i=0; i<n_squares; i++) {
	Gotoxy(x + positions(current, i).Column() * 2,
	       y + positions(current, i).Row());
	cout << ' ';
     }
     return *this;
}

// Costruisce la matrice di PieceL
void PieceL::BuildMatrix(void)
{
     positions(0, 0).Row(1);       //  +   *
     positions(0, 0).Column(0);    //  * * *
     positions(0, 1).Row(1);
     positions(0, 1).Column(1);
     positions(0, 2).Row(1);
     positions(0, 2).Column(2);
     positions(0, 3).Row(0);
     positions(0, 3).Column(2);

     positions(1, 0).Row(0);       //  + *
     positions(1, 0).Column(1);    //    *
     positions(1, 1).Row(1);       //    * *
     positions(1, 1).Column(1);
     positions(1, 2).Row(2);
     positions(1, 2).Column(1);
     positions(1, 3).Row(2);
     positions(1, 3).Column(2);

     positions(2, 0).Row(1);       //  +
     positions(2, 0).Column(0);    //  * * *
     positions(2, 1).Row(1);       //  *
     positions(2, 1).Column(1);
     positions(2, 2).Row(1);
     positions(2, 2).Column(2);
     positions(2, 3).Row(2);
     positions(2, 3).Column(0);

     positions(3, 0).Row(0);       //  + *
     positions(3, 0).Column(0);    //    *
     positions(3, 1).Row(0);       //    *
     positions(3, 1).Column(1);
     positions(3, 2).Row(1);
     positions(3, 2).Column(1);
     positions(3, 3).Row(2);
     positions(3, 3).Column(1);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceL::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : if(rot == RIGHT_ROTATE)
		      return !table(r, c) && !table(r, c + 1) &&
			     !table(r + 2, c + 1) && !table(r + 2, c + 2);
		   else
		      return !table(r, c) && !table(r, c + 1) &&
			     !table(r + 2, c) && !table(r + 2, c + 1);

	  case 1 : if(rot == RIGHT_ROTATE)
		      return !table(r + 1, c) && !table(r + 1, c + 2) &&
			     !table(r + 2, c) && !table(r, c + 2);
		   else
		      return !table(r, c) && !table(r + 1, c) &&
			     !table(r + 1, c + 2) && !table(r, c + 2);

	  case 2 : if(rot == RIGHT_ROTATE)
		      return !table(r, c) && !table(r, c + 1) &&
			     !table(r + 2, c + 1) && !table(r + 2, c + 2);
		   else
		      return !table(r, c + 1) && !table(r + 2, c + 1) &&
			     !table(r + 2, c + 2) && !table(r, c + 2);

	 default : if(rot == RIGHT_ROTATE)
		      return !table(r, c + 2) && !table(r + 1, c + 2) &&
			     !table(r + 1, c) && !table(r + 2, c);
		   else
		      return !table(r + 1, c) && !table(r + 2, c) &&
			     !table(r + 1, c + 2) && !table(r + 2, c + 2);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceL::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r, c + 1) &&
						  !table(r + 1, c - 1);
			 case RIGHT_MOVE : return !table(r, c + 3) &&
						  !table(r + 1, c + 3);
				 default : return !table(r + 2, c) &&
						  !table(r + 2, c + 1) &&
						  !table(r + 2, c + 2);
		   }

	  case 1 : switch(mov) {
			  case LEFT_MOVE : return !table(r, c) &&
						  !table(r + 1, c) &&
						  !table(r + 2, c);
			 case RIGHT_MOVE : return !table(r, c + 2) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 3);
				 default : return !table(r + 3, c + 1) &&
						  !table(r + 3, c + 2);
		   }

	  case 2 : switch(mov) {
			  case LEFT_MOVE : return !table(r + 1, c - 1) &&
						  !table(r + 2, c - 1);
			 case RIGHT_MOVE : return !table(r + 1, c + 3) &&
						  !table(r + 2, c + 1);
				 default : return !table(r + 3, c) &&
						  !table(r + 2, c + 1) &&
						  !table(r + 2, c + 2);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r, c - 1) &&
						  !table(r + 1, c) &&
						  !table(r + 2, c);
			 case RIGHT_MOVE : return !table(r, c + 2) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 2);
				 default : return !table(r + 1, c) &&
						  !table(r + 3, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceJ
void PieceJ::BuildMatrix(void)
{
     positions(0, 0).Row(0);       //  +
     positions(0, 0).Column(0);    //  * * *
     positions(0, 1).Row(1);
     positions(0, 1).Column(0);
     positions(0, 2).Row(1);
     positions(0, 2).Column(1);
     positions(0, 3).Row(1);
     positions(0, 3).Column(2);

     positions(1, 0).Row(0);       //  + * *
     positions(1, 0).Column(1);    //    *
     positions(1, 1).Row(0);       //    *
     positions(1, 1).Column(2);
     positions(1, 2).Row(1);
     positions(1, 2).Column(1);
     positions(1, 3).Row(2);
     positions(1, 3).Column(1);

     positions(2, 0).Row(1);       //  +
     positions(2, 0).Column(0);    //  * * *
     positions(2, 1).Row(1);       //      *
     positions(2, 1).Column(1);
     positions(2, 2).Row(1);
     positions(2, 2).Column(2);
     positions(2, 3).Row(2);
     positions(2, 3).Column(2);

     positions(3, 0).Row(0);       //  + *
     positions(3, 0).Column(1);    //    *
     positions(3, 1).Row(1);       //  * *
     positions(3, 1).Column(1);
     positions(3, 2).Row(2);
     positions(3, 2).Column(1);;
     positions(3, 3).Row(2);
     positions(3, 3).Column(0);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceJ::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : if(rot == RIGHT_ROTATE)
		      return !table(r, c + 1) && !table(r, c + 2) &&
			     !table(r + 2, c + 1) && !table(r + 2, c + 2);
		   else
		      return !table(r, c + 1) && !table(r, c + 2) &&
			     !table(r + 2, c + 1) && !table(r + 2, c);

	  case 1 : if(rot == RIGHT_ROTATE)
		      return !table(r + 1, c) && !table(r + 2, c) &&
			     !table(r + 1, c + 2) && !table(r + 2, c + 2);
		   else
		      return !table(r, c) && !table(r + 1, c) &&
			     !table(r + 1, c + 2) && !table(r + 2, c + 2);

	  case 2 : if(rot == RIGHT_ROTATE)
		      return !table(r, c) && !table(r, c + 1) &&
			     !table(r + 2, c) && !table(r + 2, c + 1);
		   else
		      return !table(r + 2, c) && !table(r + 2, c + 1) &&
			     !table(r, c + 1) && !table(r, c + 2);

	 default : if(rot == RIGHT_ROTATE)
		      return !table(r, c) && !table(r + 1, c) &&
			     !table(r, c + 2) && !table(r + 1, c + 2);
		   else
		      return !table(r, c) && !table(r + 1, c) &&
			     !table(r + 1, c + 2) && !table(r + 2, c + 2);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceJ::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r, c - 1) &&
						  !table(r + 1, c - 1);
			 case RIGHT_MOVE : return !table(r, c + 1) &&
						  !table(r + 1, c + 3);
				 default : return !table(r + 2, c) &&
						  !table(r + 2, c + 1) &&
						  !table(r + 2, c + 2);
		   }

	  case 1 : switch(mov) {
			  case LEFT_MOVE : return !table(r, c) &&
						  !table(r + 1, c) &&
						  !table(r + 2, c);
			 case RIGHT_MOVE : return !table(r, c + 3) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 2);
				 default : return !table(r + 1, c + 2) &&
						  !table(r + 3, c + 1);
		   }

	  case 2 : switch(mov) {
			  case LEFT_MOVE : return !table(r + 1, c - 1) &&
						  !table(r + 2, c + 1);
			 case RIGHT_MOVE : return !table(r + 1, c + 3) &&
						  !table(r + 2, c + 3);
				 default : return !table(r + 2, c) &&
						  !table(r + 2, c + 1) &&
						  !table(r + 3, c + 2);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r, c) &&
						  !table(r + 1, c) &&
						  !table(r + 2, c - 1);
			 case RIGHT_MOVE : return !table(r, c + 2) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 2);
				 default : return !table(r + 3, c) &&
						  !table(r + 3, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceT
void PieceT::BuildMatrix(void)
{
     positions(0, 0).Row(0);       //    +
     positions(0, 0).Column(0);    //  * * *
     positions(0, 1).Row(1);
     positions(0, 1).Column(-1);
     positions(0, 2).Row(1);
     positions(0, 2).Column(0);
     positions(0, 3).Row(1);
     positions(0, 3).Column(1);

     positions(1, 0).Row(0);        //  *
     positions(1, 0).Column(0);     //  * +
     positions(1, 1).Row(-1);       //  *
     positions(1, 1).Column(-1);
     positions(1, 2).Row(0);
     positions(1, 2).Column(-1);
     positions(1, 3).Row(1);
     positions(1, 3).Column(-1);

     positions(2, 0).Row(0);       //  * * *
     positions(2, 0).Column(0);    //    +
     positions(2, 1).Row(-1);
     positions(2, 1).Column(-1);
     positions(2, 2).Row(-1);
     positions(2, 2).Column(0);
     positions(2, 3).Row(-1);
     positions(2, 3).Column(1);

     positions(3, 0).Row(0);       //    *
     positions(3, 0).Column(0);    //  + *
     positions(3, 1).Row(-1);      //    *
     positions(3, 1).Column(1);
     positions(3, 2).Row(0);
     positions(3, 2).Column(1);
     positions(3, 3).Row(1);
     positions(3, 3).Column(1);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceT::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : if(rot == RIGHT_ROTATE)
		      return !table(r, c - 1) && !table(r - 1, c - 1);
		   else
		      return !table(r, c + 1) && !table(r - 1, c + 1);

	  case 1 : if(rot == RIGHT_ROTATE)
		      return !table(r - 1, c) && !table(r - 1, c + 1);
		   else
		      return !table(r + 1, c) && !table(r + 1, c + 1);

	  case 2 : if(rot == RIGHT_ROTATE)
		      return !table(r, c + 1) && !table(r + 1, c + 1);
		   else
		      return !table(r, c - 1) && !table(r + 1, c - 1);

	 default : if(rot == RIGHT_ROTATE)
		      return !table(r + 1, c) && !table(r + 1, c - 1);
		   else
		      return !table(r - 1, c ) && !table(r - 1, c - 1);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceT::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r, c - 1) &&
						  !table(r + 1, c - 2);
			 case RIGHT_MOVE : return !table(r, c + 1) &&
						  !table(r + 1, c + 2);
				 default : return !table(r + 2, c - 1) &&
						  !table(r + 2, c) &&
						  !table(r + 2, c + 1);
		   }

	  case 1 : switch(mov) {
			  case LEFT_MOVE : return !table(r - 1, c - 2) &&
						  !table(r, c - 2) &&
						  !table(r + 1, c - 2);
			 case RIGHT_MOVE : return !table(r - 1, c) &&
						  !table(r, c + 1) &&
						  !table(r + 1, c);
				 default : return !table(r + 1, c) &&
						  !table(r + 2, c - 1);
		   }

	  case 2 : switch(mov) {
			  case LEFT_MOVE : return !table(r - 1, c - 2) &&
						  !table(r, c - 1);
			 case RIGHT_MOVE : return !table(r - 1, c + 2) &&
						  !table(r, c + 1);
				 default : return !table(r, c - 1) &&
						  !table(r + 1, c) &&
						  !table(r, c + 1);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r - 1, c) &&
						  !table(r, c - 1) &&
						  !table(r + 1, c);
			 case RIGHT_MOVE : return !table(r - 1, c + 2) &&
						  !table(r, c + 2) &&
						  !table(r + 1, c + 2);
				 default : return !table(r + 1, c) &&
						  !table(r + 2, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceS
void PieceS::BuildMatrix(void)
{
     positions(0, 0).Row(1);       //  +
     positions(0, 0).Column(1);    //    * *
     positions(0, 1).Row(1);       //  * *
     positions(0, 1).Column(2);
     positions(0, 2).Row(2);
     positions(0, 2).Column(0);
     positions(0, 3).Row(2);
     positions(0, 3).Column(1);

     positions(1, 0).Row(0);       //  +
     positions(1, 0).Column(0);    //  * *
     positions(1, 1).Row(1);       //    *
     positions(1, 1).Column(0);
     positions(1, 2).Row(1);
     positions(1, 2).Column(1);
     positions(1, 3).Row(2);
     positions(1, 3).Column(1);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceS::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : return !table(r, c) && !table(r + 1, c) &&
			  !table(r + 2, c + 2);
	 default : return !table(r, c + 1) && !table(r + 2, c) &&
			  !table(r + 1, c + 2);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceS::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r + 1, c) &&
						  !table(r + 2, c - 1);
			 case RIGHT_MOVE : return !table(r + 1, c + 3) &&
						  !table(r + 2, c + 2);
				 default : return !table(r + 3, c) &&
						  !table(r + 3, c + 1) &&
						  !table(r + 2, c + 2);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r, c - 1) &&
						  !table(r + 1, c - 1) &&
						  !table(r + 2, c);
			 case RIGHT_MOVE : return !table(r, c + 1) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 2);
				 default : return !table(r + 2, c) &&
						  !table(r + 3, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceZ
void PieceZ::BuildMatrix(void)
{
     positions(0, 0).Row(1);       //  +
     positions(0, 0).Column(0);    //  * *
     positions(0, 1).Row(1);       //    * *
     positions(0, 1).Column(1);
     positions(0, 2).Row(2);
     positions(0, 2).Column(1);
     positions(0, 3).Row(2);
     positions(0, 3).Column(2);

     positions(1, 0).Row(0);       //  + *
     positions(1, 0).Column(1);    //  * *
     positions(1, 1).Row(1);       //  *
     positions(1, 1).Column(1);
     positions(1, 2).Row(1);
     positions(1, 2).Column(0);
     positions(1, 3).Row(2);
     positions(1, 3).Column(0);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceZ::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : return !table(r, c) && !table(r, c + 1) &&
			  !table(r + 2, c);
	 default : return !table(r, c) && !table(r + 2, c + 1) &&
			  !table(r + 2, c + 2);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceZ::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r + 1, c - 1) &&
						  !table(r + 2, c);
			 case RIGHT_MOVE : return !table(r + 1, c + 2) &&
						  !table(r + 2, c + 3);
				 default : return !table(r + 2, c) &&
						  !table(r + 3, c + 1) &&
						  !table(r + 3, c + 2);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r, c) &&
						  !table(r + 1, c - 1) &&
						  !table(r + 2, c - 1);
			 case RIGHT_MOVE : return !table(r, c + 2) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 1);
				 default : return !table(r + 3, c) &&
						  !table(r + 2, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceI
void PieceI::BuildMatrix(void)
{
     positions(0, 0).Row(1);       //  +
     positions(0, 0).Column(0);    //  * * * *
     positions(0, 1).Row(1);
     positions(0, 1).Column(1);
     positions(0, 2).Row(1);
     positions(0, 2).Column(2);
     positions(0, 3).Row(1);
     positions(0, 3).Column(3);

     positions(1, 0).Row(0);       //  + *
     positions(1, 0).Column(1);    //    *
     positions(1, 1).Row(1);       //    *
     positions(1, 1).Column(1);    //    *
     positions(1, 2).Row(2);
     positions(1, 2).Column(1);
     positions(1, 3).Row(3);
     positions(1, 3).Column(1);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceI::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : if(r == RIGHT_ROTATE)
		       return !table(r, c) && !table(r, c + 1) &&
			      !table(r + 2, c + 1) && !table(r + 3, c + 1) &&
			      !table(r + 2, c + 2) && !table(r + 2, c + 3);
		   else
		       return !table(r, c + 1) && !table(r, c + 2) &&
			      !table(r, c + 3) && !table(r + 2, c) &&
			      !table(r + 2, c + 1) && !table(r + 3, c + 1);

	 default : if(r == RIGHT_ROTATE)
		       return !table(r, c + 2) && !table(r + 1, c) &&
			      !table(r + 1, c + 2) && !table(r + 1, c + 3) &&
			      !table(r + 2, c) && !table(r + 3, c);
		   else
		       return !table(r, c) && !table(r + 1, c) &&
			      !table(r + 1, c + 2) && !table(r + 1, c + 3) &&
			      !table(r + 2, c + 2) && !table(r + 3, c + 2);
     }
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceI::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : switch(mov) {
			  case LEFT_MOVE : return !table(r + 1, c - 1);
			 case RIGHT_MOVE : return !table(r + 1, c + 4);
				 default : return !table(r + 2, c) &&
						  !table(r + 2, c + 1) &&
						  !table(r + 2, c + 2) &&
						  !table(r + 2, c + 3);
		   }

	 default : switch(mov) {
			  case LEFT_MOVE : return !table(r, c) &&
						  !table(r + 1, c) &&
						  !table(r + 2, c) &&
						  !table(r + 3, c);
			 case RIGHT_MOVE : return !table(r, c + 2) &&
						  !table(r + 1, c + 2) &&
						  !table(r + 2, c + 2) &&
						  !table(r + 3, c + 2);
				 default : return !table(r + 4, c + 1);
		   }
     }
}

// Costruisce la matrice di PieceO
void PieceO::BuildMatrix(void)
{
     positions(0, 1).Row(0);       //  + *
     positions(0, 1).Column(1);    //  * *
     positions(0, 2).Row(1);
     positions(0, 2).Column(0);
     positions(0, 3).Row(1);
     positions(0, 3).Column(1);
}

// Indica se il pezzo Š ruotabile nella direzione indicata da rot nel tavolo
// rappresentata dalla matrice table. Le coordinate r e c sono la riga e la
// colonna in cui si trova l'hot-spot del pezzo.
// Se non Š ruotabile restituisce 0 altrimenti un valore vero.
int PieceO::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     return 0;
}

// Indica se il pezzo si pu• spostare nella direzione indicata da mov, nel
// tavolo rappresentato dalla matrice table. Le coordinate r e c sono la
// riga e la colonna in cui si trova l'hot-spot del pezzo.
// Se non si pu• spostare restituisce 0 altrimenti un valore vero.
int PieceO::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(mov) {
	   case LEFT_MOVE : return !table(r, c - 1) && !table(r + 1, c - 1);
	  case RIGHT_MOVE : return !table(r, c + 2) && !table(r + 1, c + 2);
		  default : return !table(r + 2, c) && !table(r + 2, c + 1);
     }
}

/*
 * Funzione : GetRandomPiece
 * Restituisce un puntatore ad un nuovo pezzo casuale allocato dinamicamente.
 */

Piece* GetRandomPiece(void)
{
     int r = GetRandom(1, NUMBER_OF_PIECES);
     Piece *piece;
     switch(r) {
	   case 1 : piece = new PieceL;
		    break;
	   case 2 : piece = new PieceJ;
		    break;
	   case 3 : piece = new PieceT;
		    break;
	   case 4 : piece = new PieceS;
		    break;
	   case 5 : piece = new PieceZ;
		    break;
	   case 6 : piece = new PieceI;
		    break;
	  default : piece = new PieceO;
		    break;
     }
     assert(piece);
     return piece;
}