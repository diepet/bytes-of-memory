#ifndef _GRAFICA_H
#define _GRAFICA_H

#include <stdlib.h>
#include <iostream.h>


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

#endif

