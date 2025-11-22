/*
   TARGET Ver 0.1
   Realizzato da Diego Pettisani - 1996
*/

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <dos.h>

#include <graphics.h>

#include "mouse.cpp"

#define COLORSIGHT 1            /* colore mirino */
#define BKCOL 15		/* colore background */

void putsight(int, int);
void shoot();

int x = 320, y = 240;

main()
 {
  int gdriver = VGA, gmode = 2, errorcode;

  errorcode = registerbgidriver(EGAVGA_driver); /* registrazione driver */
  if (errorcode < 0)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  initgraph(&gdriver, &gmode, "");

  if(mouse.Exists())        /* abilita mouse se esiste e limita lo spostamento */
    mouse.Enable();         /* nella lavagna 				       */
  else
   {
    printf("Mouse Not Enable\n");
    closegraph();
    return(0);
   }

  setbkcolor(BKCOL);
  mouse.Move(320, 240);
  setwritemode(XOR_PUT);
  setcolor(COLORSIGHT);
  rectangle(x-15, y-15, x+15, y+15);
  rectangle(x-3, y-3, x+3, y+3);
  line(x, y-20, x, y-25);
  line(x, y+20, x, y+25);
  line(x+20, y, x+25, y);
  line(x-20, y, x-25, y);
  setwritemode(COPY_PUT);
  while(!kbhit())
   {
    mouse.Motion();
    mouse.Position();
    if((mouse.xCount() || mouse.yCount()))
      putsight(mouse.xPos(), mouse.yPos());

    if(mouse.LB_Dn())
     {
      sound(2400);
      shoot();
      nosound();
     }
   }
  closegraph();
 }

void putsight(int xs, int ys)
 {
  int oldset;

  oldset = getcolor();
  setcolor(COLORSIGHT);
  setwritemode(XOR_PUT);
  rectangle(x-15, y-15, x+15, y+15);
  rectangle(x-3, y-3, x+3, y+3);
  line(x, y-20, x, y-25);
  line(x, y+20, x, y+25);
  line(x+20, y, x+25, y);
  line(x-20, y, x-25, y);
  x = xs;
  y = ys;
  rectangle(x-15, y-15, x+15, y+15);
  rectangle(x-3, y-3, x+3, y+3);
  line(x, y-20, x, y-25);
  line(x, y+20, x, y+25);
  line(x+20, y, x+25, y);
  line(x-20, y, x-25, y);
  setwritemode(COPY_PUT);
  setcolor(oldset);
 }

void shoot()
 {
  setcolor(4);
  setwritemode(XOR_PUT);
  rectangle(x-1, y-1, x+1, y+1);
  rectangle(x-2, y-2, x+2, y+2);
  rectangle(x-3, y-3, x+3, y+3);
  rectangle(x-1, y-1, x+1, y+1);
  rectangle(x-2, y-2, x+2, y+2);
  rectangle(x-3, y-3, x+3, y+3);
  setwritemode(COPY_PUT);
 }