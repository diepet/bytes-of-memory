/*
   EDITFILL Ver 1.1
   Realizzato da Diego Pettisani
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ESC 27

void clear_bitmap();    /* funzione che cancella tutta la bitmap */
void view_bitmap();     /* funzione che visualizza la bitmap */
void invert_bitmap();   /* funzione che inverte i valori della bitmap */

main()
 {
  char sw;           /* variabile di switch */
  char string[4];    /* stringa per la stampa di testo */
  int x, y;          /* usate per maschera iniziale e per posizione cursore */
  int i;             /* variabile indice */
  int gdriver = DETECT, gmode, errorcode;

  initgraph(&gdriver, &gmode, "graphic");
  errorcode = graphresult();
  if (errorcode != grOk)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    exit(1); /* terminate with an error code */
   }

  outtextxy(5, 0, "Editor di bitmap per la funzione 'setfillpattern' VER 1.0");
  outtextxy(230, 10, "Realizzato da Diego Pettisani");
  outtextxy(5, 25, "F1:Inverti valori bitmap - F5:Cancella Bitmap -ESC:Uscita");

  setcolor(8);           /* stampa griglia bitmap */
  y = 15;
  for(i=0; i<64; i++)
   {
    if(i%8 == 0)  y = y + 50;
    x = i%8;
    rectangle(50+50*x, y,100+x*50, y+50);
   }

  setcolor(15);         /* stampa i numeri intorno la griglia */
  for(i=1; i<=8; i++)
   {
    sprintf(string, "%d", i);
    outtextxy(473-(i*50), 50, string);
    outtextxy(33, 35+(i*50), string);
    outtextxy(470, 35+(i*50), "00");
   }

  setfillstyle(1, 0);  /* rettangoli laterali */
  for(i=0; i<4; i++)
    bar3d(510, 120*i, 639, 120*(i+1)-1, 0, 0);

  x = 1;
  y = 1;
  setcolor(12);
  rectangle(50*x, 15+(50*y), 50+(50*x), 65+(50*y));
  while(1)
   {
    sw = getch();
    if(sw == 0)
     {
      setcolor(8);
      rectangle(50*x, 15+(50*y), 50+(50*x), 65+(50*y));
      sw = getch();
      switch(sw)
       {
	case RIGHT : x ++;
		     if(x > 8) x --;
		     break;
	case LEFT  : x --;
		     if(x < 1) x ++;
		     break;
	case DOWN  : y ++;
		     if(y > 8) y --;
		     break;
	case UP    : y --;
		     if(y < 1) y ++;
		     break;
	case 59    : invert_bitmap();	/* tasto F1 */
		     break;
	case 63    : clear_bitmap();	/* tasto F5 */
		     break;
       }
     }
    else
     {
      switch(sw)
       {
	 case  13 : if(getpixel(50*x+1, 15+(50*y)+1) == 0) /* tasto INVIO */
		     {
		      setfillstyle(1, 15);
		      floodfill(50*x+1, 15+(50*y)+1, 12);
		     }
		    else
		     {
		      setfillstyle(1, 0);
		      floodfill(50*x+1, 15+(50*y)+1, 12);
		     }
		    view_bitmap();
		    break;
	 case ESC : closegraph();
		    exit(1);
       }
     }
    setcolor(12);
    rectangle(50*x, 15+(50*y), 50+(50*x), 65+(50*y));
   }
 }

void view_bitmap()
 {
  char pattern[8];   /* vettore contente la bitmap */
  char byte[5];      /* stringa per la stampa dei valori dei byte */
  int h, l; 	     /* parte alta e parte bassa dei byte */
  int y;	     /* utilizzato per scansione griglia e come contatore */
  int i;             /* variabile di indice */

  setcolor(15);
  setfillstyle(1, 0);
  bar(465, 20, 640, 480);
  y = 1;
  h = 0;
  l = 0;
  for(i=1; i<=64; i++)        /* scansione griglia */
   {
    if(i%8 == 1)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	h = h + 8;
    if(i%8 == 2)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	h = h + 4;
    if(i%8 == 3)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	h = h + 2;
    if(i%8 == 4)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	h = h + 1;
    if(i%8 == 5)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	l = l + 8;
    if(i%8 == 6)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	l = l + 4;
    if(i%8 == 7)
      if(getpixel(50*(i%8)+10, 15+(50*y)+10) == 15)
	l = l + 2;
    if(i%8 == 0)
     {
      if(getpixel(50*8+10, 15+(50*y)+10) == 15)
	l = l + 1;
      sprintf(byte, "%x%x", h, l);
      outtextxy(470, 35+(y*50), byte);  // stampa del byte
      h = h << 4;
      h = h | l;    // fusione parte alta e parte bassa in un unico byte
      pattern[y-1] = h; // memorizzazione nell vettore del byte
      y ++;
      h = 0;
      l = 0;
     }
   }
  for(i=0; i<4; i++)	/* stampa bitmap */
   {
    setfillpattern(pattern, i+12);
    if(i + 12 == 13) setfillpattern(pattern, 9);
    bar3d(510, 120*i, 639, 120*(i+1)-1, 0, 0);
   }
 }

void clear_bitmap()
 {
  int i, j;	/* variabile indice */

  setfillstyle(1, 0);
  bar(460, 0, 640, 480);
  setcolor(15);
  for(i=0; i<4; i++)   /* pulizia rettangoli a lato */
    bar3d(510, 120*i, 639, 120*(i+1)-1, 0, 0);
  for(j=1; j<=8; j++)    /* pulizia griglia */
    for(i=1; i<=8; i++)
     {
      floodfill(50*i+1, 15+(50*j)+1, 8);
      outtextxy(470, 35+(i*50), "00");
     }
 }

void invert_bitmap()
 {
  int i, j;

  for(j=1; j<=8; j++)    /* pulizia griglia */
    for(i=1; i<=8; i++)
     {
      if(getpixel(50*i+1, 15+(50*j)+1) == 15)
       {
	setfillstyle(1, 0);
	floodfill(50*i+1, 15+(50*j)+1, 8);
       }
      else
       {
	setfillstyle(1, 15);
	floodfill(50*i+1, 15+(50*j)+1, 8);
       }
     }
  view_bitmap();
 }