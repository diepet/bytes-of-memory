#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ESC 27

void screen();		  // stampa schermo programma
void putcross(int, int);  // scrive una croce nelle coordinate x, y

main()
 {
  int gdriver = installuserdriver("SVGA256", 0), gmode = 4, errorcode;
  int x, y;       // coordinate per la stampa dei colori e della croce
  int col;        // colore selezionato
  char sw;        // carattere per lo switch
  char string[5]; // stringa per la stampa del numero del colore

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
  x = 0;
  y = 0;
  col = 0;
  putcross((x*45)+22, (y*45)+22);
  while(1)
   {
    sw = getch();
    if(sw == 0)
     {
      sw = getch();
      setfillstyle(1, col);
      bar(x*45, y*45,45*x+45, y*45+45);
      switch(sw)
       {
	case RIGHT : x ++;
		     if(x > 15) x --;
		     break;
	case LEFT  : x --;
		     if(x < 0) x ++;
		     break;
	case DOWN  : y ++;
		     if(y > 15) y --;
		     break;
	case UP    : y --;
		     if(y < 0) y ++;
		     break;
       }
      col = getpixel((x*45)+22, (y*45)+22);
     }
    if(sw == 27)
     {
      closegraph();
      exit(1);
     }
    setfillstyle(1, col);
    bar(800, 0, 1023, 600);
    setfillstyle(1, 0);
    bar(780, 640, 820, 680);
    sprintf(string, "%d", col);
    outtextxy(800, 660, string);
    putcross((x*45)+22, (y*45)+22);
   }

  getch();
  closegraph();
 }

void screen()
 {
  int i, j;    // indici
  int c;       // colore quadrati

  settextjustify(1, 1);
  c = 0;
  for(i=0; i<16; i++)
    for(j=0; j<16; j++)
     {
      setfillstyle(1, c);
      c ++;
      bar(j*45, i*45,45*j+45, i*45+45);
     }

  for(i=0; i<256; i++)
   {
    setfillstyle(1, i);
    bar(i*4, 748, (i+1)*4, 767);
   }

  setcolor(15);
  outtextxy(0, 0, "0");
  outtextxy(15*4, 740, "15");
  outtextxy(31*4, 740, "31");
  outtextxy(103*4, 740, "103");
  outtextxy(175*4, 740, "175");
  outtextxy(248*4, 740, "248");
 }

void putcross(int x, int y)
 {
  line(x-6, y-6, x+6, y+6);
  line(x+6, y-6, x-6, y+6);
 }