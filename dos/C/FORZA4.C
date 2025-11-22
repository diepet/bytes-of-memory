/*
   FORZA 4 Ver 1.0
   Realizzato da Diego Pettisani
*/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define LEFT 75
#define RIGHT 77
#define ESC 27

void table();	     	    /* funzione che stampa il tabellone */
void insert();		    /* funzione per l'inserimento delle pedine */
void control();		    /* controllo partita */
void win();		    /* stampa messaggio di vittoria */
void piece(int, int, int);  /* funzione per la stampa di una pedina */

int i, j;	/* variabili indice */
int pos;	/* posizione pedina */
int pl;	        /* numero giocatore */

main()
 {
  int gdriver = DETECT, gmode, errorcode;  /* variabile per la grafica */
  char sw;        /* switch */

  errorcode = registerbgidriver(EGAVGA_driver); /* registrazione driver */
  if (errorcode < 0)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  initgraph(&gdriver, &gmode, "");  /* inizializzazione grafica */
  errorcode = graphresult();
  if (errorcode != grOk)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  table();
  while(1)
   {
    sw = getch();
    setcolor(0);
    setfillstyle(1, 0);
    fillellipse(65*pos+120, 25, 25, 25);
    if(sw == 0)
     {
      sw = getch();
      switch(sw)
       {
	case LEFT  : pos --;
		     if(pos < 0)
		       pos ++;
		     break;
	case RIGHT : pos ++;
		     if(pos > 6)
		       pos --;
		     break;
	}
      }
     else
      {
       switch(sw)
	{
	 case 13 : insert();		/* tasto INVIO */
		   control();
		   break;
	 case 27 : closegraph();        /* tasto ESC */
		   return(1);
	}
      }
    piece(65*pos+120, 25, pl);
   }
 }   /* end of main */

void table()
 {
  cleardevice();
  setcolor(9);
  rectangle(80, 55, 550, 450);
  ellipse(55, 450, 270, 360, 25, 25);
  ellipse(575, 450, 180, 270, 25, 25);
  line(55, 475, 575, 475);
  setcolor(1);
  line(80, 450, 550, 450);
  setfillstyle(1, 1);
  floodfill(81, 56, 9);
  floodfill(100, 470, 9);
  setfillstyle(1, 0);
  setcolor(9);
  for(j=0; j<6; j++)
    for(i=0; i<7; i++)
      fillellipse(65*i+120, 65*j+90, 25, 25);
  pos = 3;
  pl = 1;
  piece(315, 25, pl);
 }  /* end of table */

void insert()
 {
  int y;

  y = 0;
  if(getpixel(65*pos+120, 65*y+90) == 0)
   {
    while(getpixel(65*pos+120, 65*y+90) == 0 && y != 6)
     {
      setfillstyle(1, 0);
      setcolor(0);
      fillellipse(65*pos+120, 65*(y-1)+90, 24, 24);
      piece(65*pos+120, 65*y+90, pl);
      delay(10);
      y ++;
     }
    pos = 3;
    if(pl == 1)
      pl = 2;
    else
      pl = 1;
   }
 }   /* end of insert */

void control()
 {
  int ctrl;
  int col;
  char string[30];

  if(pl == 2)
    col = 2;
  else
    col = 4;
  setcolor(1);
  settextjustify(CENTER_TEXT, CENTER_TEXT);

  for(j=0; j<6; j++)		  /* controllo orizzontale */
   {
    ctrl = 0;
    for(i=0; i<7; i++)
     {
      if(getpixel(65*i+120, 65*j+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  for(i=0; i<7; i++)            /* controllo verticale */
   {
    ctrl = 0;
    for(j=0; j<6; j++)
     {
      if(getpixel(65*i+120, 65*j+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  for(j=0; j<3; j++)		  /* controllo diagonale 1 */
   {
    ctrl = 0;
    for(i=0; i<7-j; i++)
     {
      if(getpixel(65*i+120, 65*(i+j)+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  for(j=0; j<3; j++)		  /* controllo diagonale 2 */
   {
    ctrl = 0;
    for(i=1+j; i<7; i++)
     {
      if(getpixel(65*i+120, 65*(i-1-j)+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  for(j=0; j<3; j++)		  /* controllo diagonale 3 */
   {
    ctrl = 0;
    for(i=0; i<6-j; i++)
     {
      if(getpixel(65*(1+i+j)+120, 65*(5-i)+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  for(j=0; j<3; j++)		  /* controllo diagonale 4 */
   {
    ctrl = 0;
    for(i=0; i<6-j; i++)
     {
      if(getpixel(65*i+120, 65*(5-i-j)+90) == col)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
       {
	win();
	getch();
	table();
       }
     }
   }

  ctrl = 0;		/* controllo riempimento pedine */
  for(j=0; j<6; j++)
    for(i=0; i<7; i++)
      if(getpixel(65*i+120, 65*j+90) != 0)
	ctrl ++;
  if(ctrl == 42)
   {
    setfillstyle(1, 14);
    bar3d(230, 200, 420, 230, 0, 0);
    outtextxy(325, 215, "Partita Terminata !!!");
    getch();
    table();
   }
 }   /* end of control */

void win()
 {
  bar3d(200, 200, 450, 230, 0, 0);
  if(pl == 2)
    outtextxy(325, 215, "Vince il giocatore VERDE");
  else
    outtextxy(325, 215, "Vince il giocatore ROSSO");
 }   /* end of win */

void piece(int xp, int yp, int player)
 {
  if(player == 1)
   {
    setcolor(2);
    setfillstyle(1, 2);
    fillellipse(xp, yp, 24, 24);
    setcolor(10);
    setfillstyle(1, 10);
    fillellipse(xp, yp, 17, 17);
    setcolor(2);
    setfillstyle(1, 2);
    fillellipse(xp, yp, 5, 5);
   }
  else
   {
    setcolor(4);
    setfillstyle(1, 4);
    fillellipse(xp, yp, 24, 24);
    setcolor(12);
    setfillstyle(1, 12);
    fillellipse(xp, yp, 17, 17);
    setcolor(4);
    setfillstyle(1, 4);
    fillellipse(xp, yp, 5, 5);
   }
 }   /* end of piece */