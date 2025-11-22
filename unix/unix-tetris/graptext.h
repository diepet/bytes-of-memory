#ifndef _GRAPTEXT_H
#define _GRAPTEXT_H

#include <iostream.h>
#include <stdlib.h>

inline void ClearScreen(void) { cout << "\033[2J\033[H"; }
inline void Gotoxy(int x, int y) { cout.form("\033[%d;%dH", y, x); }
inline char GetKey(void)
{
    system ("stty raw -echo");
    char ch;
    cin >> ch;
    system ("stty -raw echo");
    return ch;
}
inline int IsHitKey(void) { return 0; }

/*
inline void normale() { cout << "\033[0m";}
inline void neretto() { cout << "\033[1m";}
inline void inverso() { cout << "\033[7m";}
inline void cls() { cout << "\033[2J\033[H";}
inline void cursore() { cout << "\033[?25h";}
inline void no_cursore() { cout << "\033[?25l";}
inline void sottolineato() { cout << "\033[4m";}
inline void lampeggia() { cout << "\033[5m";}
inline void beep() { cout << "\007";}
inline void gotoxy(int x, int y) { cout.form("\033[%d;%dH", y, x);}
inline void graphic_on(){cout << "\033(0";}
inline void graphic_off(){cout << "\033(B";}
inline void no_buff() { system ("stty raw -echo"); }
inline void buff() { system ("stty -raw echo"); }
*/

#endif