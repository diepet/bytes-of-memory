/*
   Questo programma ruota sullo schermo utilizzando la funzione parallelogram
   e tracciando contemporaneamente un cerchio

		    Programma e funzione realizzati da Diego Pettisani - 1995
*/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

void parallelogram(int, int, int, int, int, int); /* Disegna un parallelogramma */

main()
 {
  int gdriver = DETECT, gmode, errorcode;
  double n, x;

  initgraph(&gdriver, &gmode, "graphic");
  errorcode = graphresult();
  if (errorcode != grOk)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  for(n=0; n<6.28; n=n+0.01)
   {
    x = n + 0.01;
    setcolor(15);
    putpixel(320+101*sin(n), 240+101*cos(n), getmaxcolor());
    parallelogram(320+100*sin(n), 240+100*cos(n),
		  320+100*sin(n+3.14/2), 240+100*cos(n+3.14/2),
		  320+100*sin(n+3.14), 240+100*cos(n+3.14));

    delay(3);
    parallelogram(320+100*sin(x), 240+100*cos(x),
		  320+100*sin(x+3.14/2), 240+100*cos(x+3.14/2),
		  320+100*sin(x+3.14), 240+100*cos(x+3.14));
    setcolor(0);
    parallelogram(320+100*sin(n), 240+100*cos(n),
		  320+100*sin(n+3.14/2), 240+100*cos(n+3.14/2),
		  320+100*sin(n+3.14), 240+100*cos(n+3.14));
   }
  getch();
  closegraph();
  return(0);
 }

/* Disegna un parallelograma */
void parallelogram(int x1, int y1, int x2, int y2, int x3, int y3)
 {
  line(x1, y1, x2, y2);
  line(x2, y2, x3, y3);
  line(x1, y1, x1+(x3-x2), y1+(y3-y2));
  line(x3, y3, x3-(x2-x1), y3-(y2-y1));
 }