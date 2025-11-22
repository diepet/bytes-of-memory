#include <ctype.h>
#include "graficax.h"
#include "string.cpp"
#include <conio.h>
#include <iostream.h>

string GetFile(int x, int y, int max);

void main(void)
{
   clrscr();
   string x = GetFile(1, 1, 8);
   cout << endl << x << endl;
}

// Restituisce un valore intero inserito da tastiera alla posizione x, y
// sullo schermo.
string GetFile(int x, int y, int max)
{
    char buffer[64];
    char ch;
    int i = 0;

    gotoxy(x, y);
    no_buff();
    buffer[0] = '\0';
    for(;;) {
      do
	ch = getch();
      while(isspace(ch) && ch != 13 && ch != 8);
	 switch(ch) {
	       case  8 : if(i > 0) {
			    buffer[i-1] = ' ';
			    gotoxy(x, y);
			    cout << buffer << flush;
			    buffer[--i] = '\0';
			    gotoxy(x, y);
			    cout << buffer << flush;
			  }
			  break;
		case 13 : buff();
			  return buffer;
		default : if(i < max) {
			     buffer[i++] = ch;
			     buffer[i] = '\0';
			     gotoxy(x, y);
			     cout << buffer << flush;
			  }
	 }
     }
}
