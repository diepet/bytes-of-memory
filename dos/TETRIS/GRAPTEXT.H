#ifndef _GRAPTEXT_H
#define _GRAPTEXT_H

#include <dos.h>
#include <conio.h>

// Pulisce lo schermo
inline void ClearScreen(void) { clrscr(); }

// Sposta il cursore nella posizione x, y sullo schermo
inline void Gotoxy(int x, int y) { gotoxy(x, y); }

// Restituisce immediatamente il valore del tasto premuto
inline char GetKey(void) { return getch(); }

// Restituisce valore vero se Š stato premuto un tasto
inline int IsHitKey(void) { return kbhit(); }

#endif