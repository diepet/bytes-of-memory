/*
 * File : CARTE.C
 * Questo file Š l'implementazione dell'interfaccia CARTE.H
 */

#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include "carte.h"

/*
 * Funzione : InizializzaGraficaGioco
 * Utilizzando le funzioni di graphics.h, questa funzione inizializza lo
 * schermo in modalit… grafica.
 * La modalit… grafica Š di 640*480 pixel con una palette di 16 colori.
 * La palette di colori inizialmente messa a disposizione da initgraph
 * viene modificata usando la funzione setpalette che ci permette di
 * cambiare la palette scegliendo fra 64 colori differenti.
 */

void InizializzaGraficaGioco(void)
{
    int gdriver = VGA, gmode = 2, errorcode;

    initgraph(&gdriver, &gmode, "");

    errorcode = graphresult();
    if (errorcode != grOk) {    /* viene rilevato un errore */
	printf("Errore inizializzazione grafica: %s\n",
		grapherrormsg(errorcode));
	exit(1); /* termina con un messaggio d'errore */
    }

    setpalette(3, 31);       /* modifica della palette originale */
    setpalette(13, 39);
    setpalette(12, BLACK);
    setpalette(4, 36);
}

/*
 * Funzione : StampaCartaCopertaUomo
 * Questa funzione visualizza sullo schermo alla posizione (x, y), una carta
 * coperta. La dimensione di questa carta Š di 110*160 pixel.
 * Per la creazioni di linee, archi e riempimenti di aree questa funzione
 * (e tutte le altre in seguito) utilizzano le funzioni di graphics.h
 */

void StampaCartaCopertaUomo(int x, int y)
{
   setcolor(BORDO_CARTA);
   arc(x + 10, y + 10, 90, 180, 10);     /* linee bordo carta */
   line(x + 10, y,  x + 100, y);
   arc(x + 100, y + 10, 0, 90, 10);
   line(x + 110, y + 10, x + 110, y + 150);
   arc(x + 100, y + 150, 270, 360, 10);
   line(x + 100, y + 160,  x + 10, y + 160);
   arc(x + 10, y + 150, 180, 270, 10);
   line(x, y + 150, x, y + 10);

   setfillstyle(6, 3);
   floodfill(x + 10, y + 1, BORDO_CARTA);

   setcolor(1);
   rectangle(x + 17, y + 17, x + 93, y + 143);
   setfillstyle(11, 1);
   floodfill(x + 21, y + 21, 1);
 }

/*
 * Funzione : StampaCartaCopertaCpu
 * Questa funzione visualizza sullo schermo alla posizione (x, y), una carta
 * coperta. La dimensione di questa carta Š di 45*55 pixel.
 */

void StampaCartaCopertaCpu(int x, int y)
{
   setcolor(BORDO_CARTA);
   arc(x + 3, y + 3, 90, 180, 3);
   line(x + 3, y, x + 42, y);
   arc(x + 42, y + 3, 0, 90, 3);
   line(x + 45, y + 3, x + 45, y + 52);
   arc(x + 42, y + 52, 270, 0, 3);
   line(x + 42, y + 55, x + 3, y + 55);
   arc(x + 3, y + 52, 180, 270, 3);
   line(x, y + 52, x, y + 3);

   rectangle(x + 7, y + 7, x + 38, y + 48);
   setfillstyle(6, 3);
   floodfill(x + 3, y + 3, BORDO_CARTA);
   setfillstyle(11, 1);
   floodfill(x + 21, y + 21, BORDO_CARTA);
}

/*
 * Funzione : StampaCarta
 * Questa funzione visualizza una carta nella posizione (x, y).
 * La carta Š di 110*160 pixel.
 */

void StampaCarta(int x, int y, Carta c)
{
   int i, j;

   setcolor(BORDO_CARTA);
   arc(x + 10, y + 10, 90, 180, 10);     /* linee bordo carta */
   line(x + 10, y,  x + 100, y);
   arc(x + 100, y + 10, 0, 90, 10);
   line(x + 110, y + 10, x + 110, y + 150);
   arc(x + 100, y + 150, 270, 360, 10);
   line(x + 100, y + 160,  x + 10, y + 160);
   arc(x + 10, y + 150, 180, 270, 10);
   line(x, y + 150, x, y + 10);
   setfillstyle(1, SFONDO_CARTA);
   floodfill(x + 55, y + 80, BORDO_CARTA);

   if(c.seme == CUORI || c.seme == QUADRI)
     setcolor(4);
   else
     setcolor(12);

   settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);
   settextjustify(0, 2);

   switch(c.valore) {
       case ASSO : StampaSeme(x + 47, y + 72, c.seme);
		   outtextxy(x + 10, y + 5, "A");
		   outtextxy(x + 88,y + 5, "A");
		   outtextxy(x + 10,y + 130, "A");
		   outtextxy(x + 88,y + 130, "A");
		   break;
	  case 7 : StampaSeme(x + 20, y + 19, c.seme);
		   StampaSeme(x + 70, y + 19, c.seme);
		   StampaSeme(x + 47, y + 45, c.seme);
		   StampaSeme(x + 20, y + 72, c.seme);
		   StampaSeme(x + 70, y + 72, c.seme);
		   StampaSeme(x + 20, y + 125, c.seme);
		   StampaSeme(x + 70, y + 125, c.seme);
		   outtextxy(x + 10, y + 5, "7");
		   outtextxy(x + 88,y + 5, "7");
		   outtextxy(x + 10,y + 130, "7");
		   outtextxy(x + 88,y + 130, "7");
		   break;
	  case 8 : StampaSeme(x + 20, y + 19, c.seme);
		   StampaSeme(x + 70, y + 19, c.seme);
		   StampaSeme(x + 47, y + 45, c.seme);
		   StampaSeme(x + 20, y + 72, c.seme);
		   StampaSeme(x + 70, y + 72, c.seme);
		   StampaSeme(x + 47, y + 99, c.seme);
		   StampaSeme(x + 20, y + 125, c.seme);
		   StampaSeme(x + 70, y + 125, c.seme);
		   outtextxy(x + 10, y + 5, "8");
		   outtextxy(x + 88,y + 5, "8");
		   outtextxy(x + 10,y + 130, "8");
		   outtextxy(x + 88,y + 130, "8");
		   break;
	  case 9 : StampaSeme(x + 20, y + 19, c.seme);
		   StampaSeme(x + 70, y + 19, c.seme);
		   StampaSeme(x + 20, y + 52, c.seme);
		   StampaSeme(x + 70, y + 52, c.seme);
		   StampaSeme(x + 47, y + 72, c.seme);
		   StampaSeme(x + 20, y + 92, c.seme);
		   StampaSeme(x + 70, y + 92, c.seme);
		   StampaSeme(x + 20, y + 125, c.seme);
		   StampaSeme(x + 70, y + 125, c.seme);
		   outtextxy(x + 10, y + 5, "9");
		   outtextxy(x + 88,y + 5, "9");
		   outtextxy(x + 10,y + 130, "9");
		   outtextxy(x + 88,y + 130, "9");
		   break;
	 case 10 : StampaSeme(x + 20, y + 19, c.seme);
		   StampaSeme(x + 70, y + 19, c.seme);
		   StampaSeme(x + 47, y + 35, c.seme);
		   StampaSeme(x + 20, y + 52, c.seme);
		   StampaSeme(x + 70, y + 52, c.seme);
		   StampaSeme(x + 20, y + 92, c.seme);
		   StampaSeme(x + 70, y + 92, c.seme);
		   StampaSeme(x + 47, y + 108, c.seme);
		   StampaSeme(x + 20, y + 125, c.seme);
		   StampaSeme(x + 70, y + 125, c.seme);
		   settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
		   outtextxy(x + 1, y + 5, "10");
		   outtextxy(x + 86,y + 5, "10");
		   outtextxy(x + 1, y + 130, "10");
		   outtextxy(x + 86,y + 130, "10");
		   break;
       case JACK : outtextxy(x + 10, y + 5, "J");
		   outtextxy(x + 92,y + 5, "J");
		   outtextxy(x + 10, y + 130, "J");
		   outtextxy(x + 92,y + 130, "J");
		   setcolor(12);
		   rectangle(x + 20, y + 20, x + 90, y + 140);
		   rectangle(x + 33, y + 55, x + 74, y + 105);
		   setfillstyle(1, 14);
		   floodfill(x + 50, y + 40, 12);
		   StampaSeme(x + 23, y + 25, c.seme);
		   StampaSeme(x + 70, y + 120, c.seme);
		   StampaJack(x + 35, y + 60);
		   break;
      case QUEEN : outtextxy(x + 7, y + 5, "Q");
		   outtextxy(x + 92,y + 5, "Q");
		   outtextxy(x + 7, y + 130, "Q");
		   outtextxy(x + 92,y + 130, "Q");
		   setcolor(12);
		   rectangle(x + 35, y + 55, x + 76, y + 107);
		   rectangle(x + 20, y + 20, x + 90, y + 140);
		   setfillstyle(1, 13);
		   floodfill(x + 50, y + 40, 12);
		   StampaSeme(x + 23, y + 25, c.seme);
		   StampaSeme(x + 70, y + 120, c.seme);
		   StampaQueen(x + 37, y + 58);
		   break;
       case KING : outtextxy(x + 6, y + 5, "K");
		   outtextxy(x + 92,y + 5, "K");
		   outtextxy(x + 6, y + 130, "K");
		   outtextxy(x + 92,y + 130, "K");
		   setcolor(12);
		   rectangle(x + 33, y + 50, x + 77, y + 103);
		   rectangle(x + 20, y + 20, x + 90, y + 140);
		   setfillstyle(1, 3);
		   floodfill(x + 50, y + 40, 12);
		   StampaSeme(x + 23, y + 25, c.seme);
		   StampaSeme(x + 70, y + 120, c.seme);
		   StampaKing(x + 35, y + 55);
		   break;
   }
}

/*
 * Funzione : StampaSeme
 * Questa funzione stampa un seme alla posizione (x, y). Il seme Š racchiuso
 * in un rettangolo di 16*16 pixel.
 */

void StampaSeme(int x, int y, int seme)
{
   switch(seme) {
	case CUORI  : setcolor(4);
		      setfillstyle(1, 4);
		      fillellipse(x + 5, y + 4, 3, 3);
		      fillellipse(x + 11, y + 4, 3, 3);
		      line(x + 2, y + 6, x + 8, y + 15);
		      line(x + 8, y + 15, x + 14, y + 6);
		      floodfill(x + 8, y + 8, 4);
		      break;
	case QUADRI : setcolor(4);
		      setfillstyle(1, 4);
		      line(x + 8, y, x + 2, y + 8);
		      line(x + 2, y + 8, x + 8, y + 16);
		      line(x + 8, y + 16, x + 14, y + 8);
		      line(x + 14, y + 8, x + 8, y);
		      floodfill(x + 8, y + 8, 4);
		      break;
	case FIORI  : setcolor(12);
		      setfillstyle(1, 12);
		      fillellipse(x + 8, y + 3, 3, 3);
		      fillellipse(x + 4, y + 8, 3, 3);
		      fillellipse(x + 12, y + 8, 3, 3);
		      line(x + 8, y + 7, x + 6, y + 15);
		      line(x + 10, y + 15, x + 8, y + 7);
		      line(x + 6, y + 15, x + 10, y + 15);
		      floodfill(x + 8, y + 13, 12);
		      break;
	case PICCHE : setcolor(12);
		      setfillstyle(1, 12);
		      fillellipse(x + 4, y + 8, 3, 3);
		      fillellipse(x + 12, y + 8, 3, 3);
		      line(x + 8, y, x + 1, y + 8);
		      line(x + 8, y, x + 15, y + 8);
		      line(x + 8, y + 7, x + 6, y + 15);
		      line(x + 10, y + 15, x + 8, y + 7);
		      line(x + 6, y + 15, x + 10, y + 15);
		      floodfill(x + 8, y + 13, 12);
		      floodfill(x + 8, y + 5, 12);
		      break;
   }
}

/*
 * Funzione : StampaJack
 * Visualizza il viso del fante alla posizione (x, y).
 */

void StampaJack(int x, int y)
{
    int i;

    setcolor(12);
    line(x + 1, y, x + 37, y);               /* cappello */
    line(x + 8, y + 10, x + 32, y + 10);
    line(x + 1, y, x + 8, y + 10);
    line(x + 32, y + 10, x + 37, y);
    setfillstyle(6 , 1);
    floodfill(x + 15, y + 5, 12);

    line(x + 8, y + 10, x + 7, y + 17);      /* fronte */

    line(x + 7, y + 17, x + 4, y + 23);      /* naso */
    line(x + 4, y + 23, x + 8, y + 24);
    line(x + 8, y + 24, x + 6, y + 26);

    line(x + 6, y + 26, x + 11, y + 27);     /* bocca */
    line(x + 11, y + 27, x + 7, y + 28);

    line(x + 7, y + 28, x + 9, y + 31);      /* mento */
    line(x + 9, y + 31, x + 8, y + 33);
    line(x + 8, y + 33, x + 9, y + 35);
    line(x + 9, y + 35, x + 18, y + 31);
    line(x + 12, y + 35, x + 14, y + 38);

    ellipse(x + 11, y + 15, 0, 110, 3, 1);   /* occhio */
    line(x + 10, y + 15, x + 14, y + 17);
    line(x + 14, y + 17, x + 10, y + 19);
    setfillstyle(1, 1);
    setcolor(1);
    fillellipse(x + 11, y + 17, 1, 1);

    setcolor(12);                            /* capelli */
    for(i=0; i<8; i++)
	 line(x + 18 + (i * 2), y + 10,
	      x + 20 + (i * 2), y + 35);
}

/*
 * Funzione : StampaQueen
 * Visualizza il viso della regina alla posizione (x, y).
 */

void StampaQueen(int x, int y)
{
   int i, j;

   setcolor(12);
   line(x + 6, y + 12, x + 30, y + 12);     /* corona */
   line(x, y, x + 6, y + 12);
   line(x + 30, y + 12, x + 36, y);
   line(x, y, x + 9, y + 7);
   line(x + 8, y, x + 9, y + 7);
   line(x + 8, y, x + 15, y + 7);
   line(x + 18, y, x + 15, y + 7);
   line(x + 18, y, x + 21, y + 7);
   line(x + 28, y, x + 21, y + 7);
   line(x + 28, y, x + 27, y + 7);
   line(x + 37, y, x + 27, y + 7);
   setfillstyle(1, 14);
   floodfill(x + 10, y + 6, 12);

   line(x + 7, y + 12, x + 5, y + 19);     /* fronte */

   line(x + 5, y + 19, x + 2, y + 25);     /* naso */
   line(x + 2, y + 25, x + 6, y + 26);
   line(x + 6, y + 26, x + 4, y + 28);

   setcolor(4);				   /* bocca */
   line(x + 4, y + 28, x + 9, y + 29);
   line(x + 9, y + 29, x + 5, y + 30);
   setcolor(12);

   line(x + 5, y + 30, x + 7, y + 33);     /* mento */
   line(x + 7, y + 33, x + 6, y + 35);
   line(x + 6, y + 35, x + 7, y + 37);
   line(x + 7, y + 37, x + 17, y + 33);
   line(x + 10, y + 37, x + 12, y + 40);

   ellipse(x + 9, y + 17, 0, 110, 3, 1);   /* occhio */
   line(x + 8, y + 17, x + 12, y + 19);
   line(x + 12, y + 19, x + 8, y + 21);
   setfillstyle(1, 1);
   setcolor(1);
   fillellipse(x + 9, y + 19, 1, 1);
   setcolor(12);

   for(j=0; j<7; j++)                      /* capelli */
       for(i=0; i<4; i++)
	   ellipse(x + 18 +(j * 2), y + 17 + (i * 8), 90, 270, 3, 4);

   setcolor(1);                            /* velo */
   line(x + 17, y + 12, x + 29, y + 12);
   ellipse(x + 30, y + 12, 180, 290, 14, 32);
   line(x + 29, y + 12, x + 35, y + 42);
   setfillstyle(8, 14);
   floodfill(x + 24, y + 17, 1);
}

/*
 * Funzione : StampaKing
 * Visualizza il viso del re alla posizione (x, y).
 */

void StampaKing(int x, int y)
{
    int i;

    setcolor(12);                            /* corona */
    line(x + 8, y + 15, x + 32, y + 15);
    line(x, y, x + 8, y + 15);
    line(x + 32, y + 15, x + 40, y);
    line(x, y, x + 11, y + 7);
    line(x + 10, y, x + 11, y + 7);
    line(x + 10, y, x + 17, y + 7);
    line(x + 20, y, x + 17, y + 7);
    line(x + 20, y, x + 23, y + 7);
    line(x + 30, y, x + 23, y + 7);
    line(x + 30, y, x + 29, y + 7);
    line(x + 40, y, x + 29, y + 7);
    setfillstyle(1, 14);
    floodfill(x + 12, y + 9, 12);

    line(x + 8, y + 15, x + 7, y + 22);     /* fronte */

    line(x + 7, y + 22, x + 4, y + 28);     /* naso */
    line(x + 4, y + 28, x + 8, y + 29);
    line(x + 8, y + 29, x + 6, y + 31);

    line(x + 6, y + 31, x + 11, y + 32);    /* bocca */
    line(x + 11, y + 32, x + 7, y + 33);

    line(x + 7, y + 33, x + 9, y + 36);     /* mento */
    line(x + 9, y + 36, x + 8, y + 38);
    line(x + 8, y + 38, x + 9, y + 40);
    line(x + 9, y + 40, x + 18, y + 36);
    line(x + 14, y + 40, x + 16, y + 43);

    setcolor(6);                            /* barba */
    for(i=0; i<4; i++)
	line(x + 8 + (i * 1), y + 36,
	     x + 9 + (i * 1), y + 39 );

    for(i=0; i<8; i++)                      /* capelli */
	line(x + 18 + (i * 2), y + 15,
	     x + 20 + (i * 2), y + 40);

    setcolor(12);                           /* occhio */
    ellipse(x + 11, y + 20, 0, 110, 3, 1);
    line(x + 10, y + 20, x + 14, y + 22);
    line(x + 14, y + 22, x + 10, y + 24);
    setfillstyle(1, 1);
    setcolor(1);
    fillellipse(x + 11, y + 22, 1, 1);
}
