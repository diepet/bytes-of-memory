/*
   Funzione che visualizza sullo schermo una finestra (in modalita testo) con
   il colore del background e del testo corrente

				 Funzione compilata da Diego Pettisani - 1995
*/
#include <stdio.h>
#include <conio.h>

void win(int, int, int, int);

main()
 {
  clrscr();
  printf("La funzione win permettere di scrivere delle finestre con il colore del\n");
  printf("background e del testo corrente\n\n");
  printf("Nell'esempio viene scritta una finestra verde con testo bianco di\n");
  printf("coordinate (20, 10, 60, 22)");
  textcolor(15);
  textbackground(2);
  win(20, 10, 60, 22);

  getch();
 }

void win(int x1, int y1, int x2, int y2)
 {
  int i;

  if(x1 > x2)
   {
    i = x1;
    x1 = x2;
    x2 = i;
   }
  if(y1 > y2)
   {
    i = y1;
    y1 = y2;
    y2 = i;
   }

  window(x1, y1, x2, y2);
  clrscr();
  window(1, 1, 80, 25);
  gotoxy(x1, y1);
  cprintf("É");
  for(i=0; i<x2-x1-1; i++) cprintf("Í");
  cprintf("»");
  for(i=0; i<=y2-y1-1; i++)
   {
    gotoxy(x2, y1+1+i);
    cprintf("º");
   }
  gotoxy(x2, y2);
  cprintf("¼");
  gotoxy(x1+1, y2);
  for(i=0; i<x2-x1-1; i++) cprintf("Í");
  gotoxy(x1, y2);
  cprintf("È");
  for(i=0; i<y2-y1-1; i++)
   {
    gotoxy(x1, y1+1+i);
    cprintf("º");
   }
  window(1, 1, 80, 25);
 }