#include "graptext.h"
#include "random.h"
#include "piece.h"
#include "matrix.h"
#include "coordin.h"


Piece::Piece(int n_sq, int n_pos, int i_row, int i_space, char ch) :
positions(n_pos, n_sq), n_squares(n_sq), n_positions(n_pos),
init_row(i_row), init_space(i_space), isA(ch), current_pos(INIT_POS)
{

}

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

int PieceS::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : return !table(r, c) && !table(r + 1, c) &&
			  !table(r + 2, c + 2);
	 default : return !table(r, c + 1) && !table(r + 2, c) &&
			  !table(r + 1, c + 2);
     }
}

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

int PieceZ::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     switch(current_pos) {
	  case 0 : return !table(r, c) && !table(r, c + 1) &&
			  !table(r + 2, c);
	 default : return !table(r, c) && !table(r + 2, c + 1) &&
			  !table(r + 2, c + 2);
     }
}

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

void PieceO::BuildMatrix(void)
{
     positions(0, 1).Row(0);       //  + *
     positions(0, 1).Column(1);    //  * *
     positions(0, 2).Row(1);
     positions(0, 2).Column(0);
     positions(0, 3).Row(1);
     positions(0, 3).Column(1);
}

int PieceO::IsRotatable(Rotation rot, const Matrix<int> &table, int r, int c) const
{
     return 0;
}

int PieceO::IsMovable(Movement mov, const Matrix<int> &table, int r, int c) const
{
     switch(mov) {
	   case LEFT_MOVE : return !table(r, c - 1) && !table(r + 1, c - 1);
	  case RIGHT_MOVE : return !table(r, c + 2) && !table(r + 1, c + 2);
		  default : return !table(r + 2, c) && !table(r + 2, c + 1);
     }
}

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