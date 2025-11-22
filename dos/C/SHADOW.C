/*
   Funzioni che permettono ombre e la loro scomparsa sullo schermo.
   Per poter utilizzare queste funzioni bisogna essere in possesso di un
   driver grafico Super VGA

			    Funzioni compilate da Diego Pettisani - 1996
*/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <dos.h>

void screen();  // disegna alcune figure colorate sullo schermo
void shadow(int, int, int, int); // disegna un ombra
void light(int, int, int, int);  // cancella un ombra

main()
 {
  int gdriver = installuserdriver("SVGA256", 0), gmode = 4, errorcode;
  int i;
  int x, y;

  initgraph(&gdriver, &gmode, "graphic");
  errorcode = graphresult();
  if (errorcode != grOk)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  screen();
  getch();
  shadow(720, 480, 512, 300);
  getch();
  light(720, 480, 512, 300);
  getch();
  closegraph();
 }

void shadow(int x1, int y1, int x2, int y2)
 {
  int xs, ys;

  if(x2 < x1)
   {
    xs = x1;
    x1 = x2;
    x2 = xs;
   }

  if(y2 < y1)
   {
    ys = y1;
    y1 = y2;
    y2 = ys;
   }

  for(ys=y1; ys<y2; ys++)
     for(xs=x1; xs<x2; xs++)
	putpixel(xs, ys, getpixel(xs, ys)+72);
 }

void light(int x1, int y1, int x2, int y2)
 {
  int xl, yl;

  if(x2 < x1)
   {
    xl = x1;
    x1 = x2;
    x2 = xl;
   }

  if(y2 < y1)
   {
    yl = y1;
    y1 = y2;
    y2 = yl;
   }

  for(yl=y1; yl<y2; yl++)
     for(xl=x1; xl<x2; xl++)
	putpixel(xl, yl, getpixel(xl, yl)-72);
 }

void screen()
 {
  setfillstyle(1, 80);
  floodfill(1, 1, 1);
  setcolor(44);
  circle(512, 384, 300);
  setfillstyle(1, 45);
  floodfill(512, 384, 44);
  setfillstyle(1, 38);
  bar(400, 300, 700, 600);
  setfillstyle(1, 35);
  fillellipse(650, 340, 200, 100);
 }