#include <iostream.h>
#include <stdlib.h>
#include <math.h>
#include "graptext.h"
#include "clock.h"
#include "matrix.h"
#include "coordin.h"
#include "piece.h"
#include "table.h"


Table::Table(int r, int c, int x, int y) : table(r + 3, c + 2, 0),
					   screen_x(x), screen_y(y),
					   level(1), lines(0),
					   score(0)
{
    if(r < 2 || c < 4) {
	cerr << "Error : Dimensions of the table too short" << endl;
	exit(-1);
    }
    table.Row(0, 1);
    table.Row(1, 0);
    table.Row(r + 2, 1);
    table.Column(0, 1);
    table.Column(c + 1, 1);
}

const Table& Table::Show(void) const
{
    int i, j;
    for(i=2; i<table.Rows(); i++) {
       for(j=0; j<table.Columns(); j++) {
	   Gotoxy(screen_x + j * 2, screen_y + i);
	   if(table(i, j)) cout << (char) table(i, j);
	   else cout << ' ';
       }
    }
    return *this;
}

Table& Table::InsertPiece(const Piece &p, int r, int c)
{
    int current = p.current_pos;
    for(int i=0; i<p.n_squares; i++)
	table(r + p.positions(current, i).Row(),
	      c + p.positions(current, i).Column()) = p.isA;
    return *this;
}

Table& Table::DeletePiece(const Piece &p, int r, int c)
{
    int current = p.current_pos;
    for(int i=0; i<p.n_squares; i++)
	table(r + p.positions(current, i).Row(),
	      c + p.positions(current, i).Column()) = 0;
    return *this;
}

int Table::ThrowPiece(Piece &p)
{
/*
    char ch;
    int hot_r = p.init_row;
    int hot_c = (int) ((double) (table.Columns() - 1) / 2 + 0.5) -
		(p.init_space / 2);
    Clock start, end;
    double freq = INIT_FREQ - ( (level - 1) * STEP_FREQ );
    int quit;

    if(!p.IsMovable(DOWN_MOVE, table, hot_r - 1, hot_c)) {
	 InsertPiece(p, hot_r, hot_c);
	 Show();
	 return 0;
    }

    InsertPiece(p, hot_r, hot_c);
    Show();
    while(1) {
       quit = 0;
       start = GetClock();
       while(!quit) {
	  if(IsHitKey()) ch = GetKey();
	  switch(ch) {
	    case LEFT_KEY : if(p.IsMovable(LEFT_MOVE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       hot_c--;
			       InsertPiece(p, hot_r, hot_c);
			       Show();
			    }
			    break;
	   case RIGHT_KEY : if(p.IsMovable(RIGHT_MOVE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       hot_c++;
			       InsertPiece(p, hot_r, hot_c);
			       Show();
			    }
			    break;
     case LEFT_ROTATE_KEY : if(p.IsRotatable(LEFT_ROTATE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Rotate(LEFT_ROTATE);
			       InsertPiece(p, hot_r, hot_c);
			       Show();
			    }
			    break;
   case RIGHT_ROTATE_KEY  : if(p.IsRotatable(RIGHT_ROTATE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Rotate(RIGHT_ROTATE);
			       InsertPiece(p, hot_r, hot_c);
			       Show();
			    }
			    break;
	    case DOWN_KEY : DeletePiece(p, hot_r, hot_c);
			    while(p.IsMovable(DOWN_MOVE, table, hot_r, hot_c))
				hot_r++;
			    InsertPiece(p, hot_r, hot_c);
			    Show();
			    quit = 1;
	  }
	  end = GetClock();
	  if(GetTimeBetween(start, end) > freq) quit = 1;
	  ch = 0;
       }
       if(p.IsMovable(DOWN_MOVE, table, hot_r, hot_c)) {
	   DeletePiece(p, hot_r, hot_c);
	   hot_r++;
	   InsertPiece(p, hot_r, hot_c);
	   Show();
       } else {
	   CheckRows();
	   return 1;
       }
    }
*/

    char ch;
    int hot_r = p.init_row;
    int hot_c = (int) ((double) (table.Columns() - 1) / 2 + 0.5) -
		(p.init_space / 2);
    Clock start, end;
    double freq = INIT_FREQ - ( (level - 1) * STEP_FREQ );
    int quit;

    if(!p.IsMovable(DOWN_MOVE, table, hot_r - 1, hot_c)) {
	 InsertPiece(p, hot_r, hot_c);
	 p.Draw(screen_x + hot_c * 2, screen_y + hot_r);
	 return 0;
    }

    InsertPiece(p, hot_r, hot_c);
    Show();
    while(1) {
       quit = 0;
       start = GetClock();
       while(!quit) {
	  if(IsHitKey()) ch = GetKey();
	  switch(ch) {
	    case LEFT_KEY : if(p.IsMovable(LEFT_MOVE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
			       hot_c--;
			       InsertPiece(p, hot_r, hot_c);
			       p.Draw(screen_x + hot_c * 2, screen_y + hot_r);;
			    }
			    break;
	   case RIGHT_KEY : if(p.IsMovable(RIGHT_MOVE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
			       hot_c++;
			       InsertPiece(p, hot_r, hot_c);
			       p.Draw(screen_x + hot_c * 2, screen_y + hot_r);
			    }
			    break;
     case LEFT_ROTATE_KEY : if(p.IsRotatable(LEFT_ROTATE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
			       p.Rotate(LEFT_ROTATE);
			       InsertPiece(p, hot_r, hot_c);
			       p.Draw(screen_x + hot_c * 2, screen_y + hot_r);;
			    }
			    break;
   case RIGHT_ROTATE_KEY  : if(p.IsRotatable(RIGHT_ROTATE, table, hot_r, hot_c)) {
			       DeletePiece(p, hot_r, hot_c);
			       p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
			       p.Rotate(RIGHT_ROTATE);
			       InsertPiece(p, hot_r, hot_c);
			       p.Draw(screen_x + hot_c * 2, screen_y + hot_r);
			    }
			    break;
	    case DOWN_KEY : DeletePiece(p, hot_r, hot_c);
			    p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
			    while(p.IsMovable(DOWN_MOVE, table, hot_r, hot_c))
				hot_r++;
			    InsertPiece(p, hot_r, hot_c);
			    p.Draw(screen_x + hot_c * 2, screen_y + hot_r);
			    quit = 1;
	  }
	  end = GetClock();
	  if(GetTimeBetween(start, end) > freq) quit = 1;
	  ch = 0;
       }
       if(p.IsMovable(DOWN_MOVE, table, hot_r, hot_c)) {
	   DeletePiece(p, hot_r, hot_c);
	   p.Erase(screen_x + hot_c * 2, screen_y + hot_r);
	   hot_r++;
	   InsertPiece(p, hot_r, hot_c);
	   p.Draw(screen_x + hot_c * 2, screen_y + hot_r);
       } else {
	   CheckRows();
	   return 1;
       }
    }
}

Table& Table::Reset(void)
{
    table.InitMatrix(0);
    table.Row(0, 1);
    table.Row( table.Rows() - 1, 1);
    table.Column(0, 1);
    table.Column( table.Columns() - 1, 1);
    level = 1;
    lines = 0;
    score = 0;
    return *this;
}

void Table::CheckRows(void)
{
    int i, j;
    int counter;
    int full_rows = 0;
    int squares_row = table.Columns() - 2;

    for(i=table.Rows()-2; i>=2; i--) {
	 counter = 0;
	 for(j=1; j<table.Columns()-1; j++)
	      if(table(i, j)) counter++;
	 if(counter == squares_row) full_rows++;
	 else if(full_rows > 0) {
	     table.CopyRow(i + full_rows, i);
	     for(j=1; j<table.Columns()-1; j++)  table(i, j) = 0;
	 }
    }

    lines += full_rows;
    if(full_rows) score += ( pow(2, full_rows - 1) * BASE_SCORE );
    level = lines / INCREASE_LEVEL + 1;
    if(full_rows) Show();
}