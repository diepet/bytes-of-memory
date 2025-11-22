/*     Turbo Paint C++  Ver 2.1 Copyright(c) 1996 by Diego Pettisani     */

/*
       Editor di bitmap di dimensioni 320 * 240 pixel * 16 colori, le bitmap
       create possono essere salvate sul disco (con l'estensione .TPC) e
       riprese da qualsiasi altro programma scritto in Turbo C++
*/

#include <graphics.h>           /* libreria grafica */

#include <stdio.h>	        /* librerie standard */
#include <conio.h>
#include <stdlib.h>
#include <math.h>
#include <dos.h>
#include <string.h>

#include "mouse.cpp"                    /* librerie mouse */

#define UP 72		/* definisce codici ascii dei tasti del cursore */
#define DOWN 80         /* e del tasto ESC				*/
#define LEFT 75
#define RIGHT 77
#define HOME 71
#define PAGUP 73
#define PAGDN 81
#define END 79
#define ESC 27

			/* funzioni del programma */

void introduction();         /* presentazione programma */
void screen();               /* preparazione schermo */
void repaint();              /* reset schermo e variabili */
void help();	             /* help su tasti funzione */
void load();                 /* apri disegno */
void save();                 /* salva disegno */
void savenow();              /* salvataggio veloce disegno */
void colorpen();             /* cambia colore pennello */
void background();           /* cambia colore sfondo */
void paint();                /* dipingi spazio */
void dline();                /* disegna linea */
void rect();                 /* disegna rettangolo */
void colorect();             /* disegna rettangolo colorato */
void circ();                 /* disegna cerchio */
void ellip();                /* disegna archi ed ellissi */
void colorcirc();            /* disegna cerchi ed ellissi colorati */
void text();	             /* scrivi testo */
void select();	             /* seleziona un area */
void copy(int, int);	     /* copia area selezionata*/
void cut(int, int);	     /* taglia area */
void cancel(int, int);	     /* cancella area selezionata */
void paste();	             /* incolla area copiata */
void move();                 /* sposta cursore */
void movecur(int *, int *, char); /* funzione per lo spostamento di un cursore */
int choosecol(int *);        /* funzione per la scelta dei colori */
int choosestyle(int *);      /* funzione per la scelta dello stile */
int choosecolborde(int *);   /* funzione per la scelta del colore del bordo */
int end();	             /* conferma uscita dal programma */
int getstring(char *, int);  /* funzione che memorizza una stringa limitata */

			 /* variabili del programma */

short int x, y;         /* posizione cursore */
short int setcol;       /* colore del pennello */
short int bkcol;        /* colore del background */
short int curcol;	/* colore del cursore */
short int oldc;         /* colore del pixel occupato dal cursore */

FILE *fp;               /* puntatore a struttura file */
char *filename;         /* nome file corrente */

void *picture;          /* punta all' area copiata */
unsigned int dim;       /* dimensione (in pixel) dell' area da copiare */
short int xp, yp;       /* lunghezze rettangolo di paste */

int i;                  /* indice */
char buffer[20];        /* buffer di input */

main()
{
 int gdriver = DETECT, gmode, errorcode;  /* variabili per caricare i driver grafici */
 char sw;                /* variabile di switch */
 int mf;		 /* flag per il mouse */
 int xm1, ym1, xm2, ym2; /* variabili x, y per disegnare usando il mouse */

   /* inizializzazione grafica */
 initgraph(&gdriver, &gmode, "graphic");
 errorcode = graphresult();
 if (errorcode != grOk)
  {
   printf("Graphics error: %s\n", grapherrormsg(errorcode));
   printf("Press any key to halt:");
   getch();
   exit(1);
  }

 introduction();               /* presentazione iniziale */
 getch();
 cleardevice();

			 /* modifica dei colori della palette originale */
 setpalette(3, 38);          /* modifica colore 3 in giallo scuro */
 setpalette(9, 11);          /* modifica colore 9 in celeste */
 setpalette(12, 52);         /* modifica colore 12 in arancione */
 setpalette(13, BLACK);      /* modifica colore 13 in nero */
 setpalette(14, 54);         /* modifica colore 14 in giallo */

 setcol = 15;            /* reset variabili */
 bkcol = 0;
 curcol = 15;
 screen();
 x = 320;
 y = 240;
 settextjustify(CENTER_TEXT, CENTER_TEXT);
 outtextxy(320, 375, "Senza Titolo");
 settextjustify(LEFT_TEXT, TOP_TEXT);
 filename[1] = '';     /* carattere di controllo per sapere se la bitmap Š stata salvata su un file */
 putpixel(x, y, curcol);
 oldc = 0;

 if(mouse.Exists())        /* abilita mouse se esiste e limita lo spostamento */
   mouse.Enable();         /* nella lavagna 				       */
 mouse.xLimit(160, 480);
 mouse.yLimit(120, 360);
 mouse.Move(320, 240);

 while(1)     /* avvio programma */
  {
   setcolor(setcol);
   mouse.Motion();   /* legge contatori della distanza dall'ultima chiamata alla funzione */
   mouse.Position(); /* legge posizione mouse */
   if((mouse.xCount() || mouse.yCount()) && (!mouse.LB_Dn()))   /* se viene mosso il mouse con */
    {                                                           /* il tasto sinistro lasciato  */
     putpixel(x, y, oldc);     /* ripristina il colore del pixel occupato dal cursore */
     x = mouse.xPos();         /* assegna alla variabile x la posizione x del mouse */
     y = mouse.yPos();         /* assegna alla variabile y la posizione y del mouse */
     oldc = getpixel(x, y);    /* memorizza il colore del pixel occupato dal cursore */

     if(oldc == curcol)        /* visualizza cursore sullo schermo,    */
       putpixel(x, y, bkcol);  /* se il colore del cursore Š uguale    */
     else                      /* a oldc il cursore viene visualizzato */
       putpixel(x, y, curcol); /* con il colore del background		*/
    }
   if(!mouse.LB_Dn())      /* se il tasto sinistro del mouse non Š premuto */
     mf = 0;
   if(mouse.LB_Dn() && mf == 0)  /* quando il tasto sinistro viene premuto per la prima volta */
    {
     mf = 1;         /* pone mf = 1 */
     xm1 = x;        /* assegna a due coppie di variabili la posizione del cursore */
     xm2 = x;
     ym1 = y;
     ym2 = y;
     line(xm1, ym1, xm2, ym2);   /* disegna linea iniziale */
     oldc = setcol;   /* pone il colore del pixel occupato dal cursore uguale a setcol */
    }
   if(mouse.LB_Dn() && mf == 1)  /* se il tasto sinistro Š rimasto premuto dal ciclo precedente */
    {
     xm2 = mouse.xPos();    /* assegna a xm2 e a ym2 la posizione del mouse */
     ym2 = mouse.yPos();
     line(xm1, ym1, xm2, ym2);  /* traccia una linea dalla precedente posizione del mouse */
     xm1 = xm2;         /* memorizza la posizione del mouse (per il ciclo successivo) */
     ym1 = ym2;
     x = xm2;         /* assegna alla posizione del cursore la posizione del mouse */
     y = ym2;
    }

   sw = -1;          /* pone sw = -1 per evitare errori */
   if(kbhit())       /* se viene premuto un tasto viene assegnato a sw */
     sw = getch();
   if(sw == 0)           /* se il tasto premuto Š un tasto speciale */
    {                /* quando viene premuto un tasto per muovere il cursore, ripristina il colore   */
     sw = getch();   /* del pixel occupato dal cursore, viene modificata la posizione del cursore    */
     switch(sw)      /* (secondo il valore di sw), viene memorizzato il colore della nuova posizione */
      {              /* e infine viene scritto il cursore 					     */
       case DOWN : putpixel(x, y, oldc);     /* freccia in gi— */
		   y ++;
		   if(y == 361) y = 360;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
	 case UP : putpixel(x, y, oldc);     /* freccia in su */
		   y --;
		   if(y == 119) y = 120;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
      case RIGHT : putpixel(x, y, oldc);     /* freccia a destra */
		   x ++;
		   if(x == 481) x = 480;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
       case LEFT : putpixel(x, y, oldc);     /* freccia a sinistra */
		   x --;
		   if(x == 159) x = 160;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
       case HOME : putpixel(x, y, oldc);     /* Tasto Home */
		   x --;
		   y --;
		   if(x == 159) x = 160;
		   if(y == 119) y = 120;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
      case PAGUP : putpixel(x, y, oldc);     /* Tasto Pag Up */
		   x ++;
		   y --;
		   if(x == 481) x = 480;
		   if(y == 119) y = 120;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
      case PAGDN : putpixel(x, y, oldc);     /* Tasto Pag Down */
		   x ++;
		   y ++;
		   if(x == 481) x = 480;
		   if(y == 361) y = 360;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
	case END : putpixel(x, y, oldc);     /* Tasto End */
		   x --;
		   y ++;
		   if(x == 159) x = 160;
		   if(y == 361) y = 360;
		   oldc = getpixel(x, y);
		   if(oldc == curcol)
		     putpixel(x, y, bkcol);
		   else
		     putpixel(x, y, curcol);
		   break;
	 case -96: putpixel(x, y, setcol);
		   y ++;            /* ALT + freccia in gi— */
		   if(y == 361) y = 360;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case-104: putpixel(x, y, setcol);
		   y --;            /* ALT + freccia in su */
		   if(y == 119) y = 120;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case -99: putpixel(x, y, setcol);
		   x ++;            /* ALT + freccia a destra */
		   if(x == 481) x = 480;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case-101: putpixel(x, y, setcol);
		   x --;            /* ALT + freccia a sinistra */
		   if(x == 159) x = 160;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case-105: putpixel(x, y, setcol);
		   x --;            /* ALT + Home */
		   y --;
		   if(x == 159) x = 160;
		   if(y == 119) y = 120;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case-103: putpixel(x, y, setcol);
		   x ++;            /* ALT + Pag Up */
		   y --;
		   if(x == 481) x = 480;
		   if(y == 119) y = 120;
		   putpixel(x, y, setcol);
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case -95: putpixel(x, y, setcol);
		   x ++;            /* ALT + Pag Down */
		   y ++;
		   if(x == 481) x = 480;
		   if(y == 361) y = 360;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case -97: putpixel(x, y, setcol);
		   x --;            /* ALT + End */
		   y ++;
		   if(x == 159) x = 160;
		   if(y == 361) y = 360;
		   oldc = setcol;
		   putpixel(x, y, curcol);
		   break;
	 case  82: select();     /* tasto Insert */
		   break;
	 case -94: paste();      /* ALT + Insert */
		   break;
	 case 59 : help();       /* tasto F1 */
		   break;
	 case 60 : savenow();    /* tasto F2 */
		   break;
	 case 61 : load();       /* tasto F3 */
		   break;
	 case 62 : save();       /* tasto F4 */
		   break;
	 case 63 : repaint();    /* tasto F5 */
		   break;
      }
     mouse.Move(x, y);    /* sposta il mouse nella posizione del cursore */
    }
   else
    {
     switch(sw)
      {
	 case 13 : oldc = setcol;   /* tasto <Invio>: scrive un pixel assegnando ad oldc, setcol */
		   break;
	 case '0': colorpen();      /* se vengono premuti i seguenti tasti il programma */
		   break;           /* esegue una funzione			       */
	 case '1': background();
		   break;
	 case '2': paint();
		   break;
	 case '3': dline();
		   break;
	 case '4': rect();
		   break;
	 case '5': colorect();
		   break;
	 case '6': circ();
		   break;
	 case '7': ellip();
		   break;
	 case '8': colorcirc();
		   break;
	 case '9': text();
		   break;
	 case  9 : move();	    /* tasto TAB */
		   break;
	case ESC : if(end())
		    {
		     free(picture);   /* liberia la memoria allocata da picture */
		     closegraph();    /* chiude la modalit… grafica e ritorna alla modalit… testo */
		     exit(1);         /* uscita dal programma */
		    }
		   break;
      }
    }
   gotoxy(65, 2);         /* stampa sullo schermo della posizione del cursore */
   printf("x=%d ; y=%d",x, y);
   setcolor(setcol);
  }
}   /* fine main */

/* Visualizza lo schermo del programma */
void screen()
 {
  char nc[5];             /* stringa per stampa del numero del colore */

  setfillstyle(1, 8);     /* sfondo grigio */
  floodfill(1, 1, 15);
  setcolor(15);

  setfillstyle(1, 0);
  bar3d(159, 119, 481, 361, 0, 0);    /* lavagna */

  setfillstyle(1, 13);                /* quadrati coordinate cursore */
  bar3d(503, 9, 624, 36, 0, 0);
  bar3d(507, 13, 620, 32, 0, 0);

  setfillstyle(SOLID_FILL, setcol);   /* colore pennello */
  bar(504, 49, 624, 76);

  setfillstyle(1, 7);                 /* tasti funzioni */
  for(i=0; i<6; i++)
   {
    bar3d(530, 151+(i*30), 560, 180+(i*30), 0, 0);
    bar3d(561, 151+(i*30), 591, 180+(i*30), 0, 0);
    setcolor(13);
    line(560, 180+(i*30), 560, 150+(i*30));
    line(560, 180+(i*30), 530, 180+(i*30));
    line(591, 180+(i*30), 591, 150+(i*30));
    line(591, 180+(i*30), 561, 180+(i*30));
    setcolor(15);
   }

  for(i=0; i<5; i++)                  /* numeri tasti */
   {
    sprintf(nc, "%d", i*2);
    outtextxy(517, 162+(i*30), nc);
    sprintf(nc, "%d", i*2+1);
    outtextxy(597, 162+(i*30), nc);
   }
  outtextxy(500, 312, "Ins");
  outtextxy(597, 307, "ALT+");
  outtextxy(600, 317, "Ins");

  for(i=1; i<=2; i++)                 /* tasto colore pennello */
   {
    setfillstyle(1, i);
    bar(535, 145+(i*10), 545, 155+(i*10));
   }
  for(i=1; i<=2; i++)
   {
    setfillstyle(1, i+2);
    bar(545, 145+(i*10), 555, 155+(i*10));
   }

  setfillstyle(1, 0);                /* tasto colore background */
  bar3d(565, 158, 585, 172, 0, 0);
  outtextxy(568, 162, "Bk");

  setcolor(4);                       /* tasto dipingi spazio */
  circle(550, 198, 5);
  setfillstyle(7, 5);
  floodfill(550, 198, 4);
  setcolor(13);
  line(541, 188, 551, 198);
  line(551, 198, 531, 198);
  line(531, 198, 541, 188);
  setfillstyle(6, 2);
  floodfill(541, 189, 13);

  setcolor(13);                       /* tasto disegna linea */
  line(565, 188, 585, 202);

  rectangle(535, 218, 555, 232);     /* tasto rettangolo */

  setfillstyle(1, 8);                /* tasto rettangolo colorato */
  bar3d(565, 218, 585, 232, 0, 0);

  circle(545, 255, 10);              /* tasto cerchio */

  ellipse(575, 255, 0, 360, 10, 7);  /* tasto ellissi e archi */

  setfillstyle(1, 8);                /* tasto cerchi ed ellissi colorati */
  fillellipse(545, 285, 10, 7);

  outtextxy(564, 281, "Abc");        /* tasto scrivi testo */

  setlinestyle(DOTTED_LINE, 0, 1);   /* tasto seleziona */
  rectangle(535, 308, 555, 322);
  setlinestyle(SOLID_LINE, 0, 1);

  line(565, 308, 565, 322);           /* tasto incolla */
  line(565, 308, 580, 308);
  line(565, 322, 585, 322);
  line(585, 322, 585, 312);
  line(580, 308, 585, 313);
  line(580, 308, 580, 313);
  line(580, 313, 585, 313);
  setfillstyle(1, 15);
  floodfill(566, 309, 13);
  floodfill(581, 312, 13);

  setcolor(15);				/* men— */
  outtextxy(506, 132, "TASTI FUNZIONI");
  outtextxy(40, 122, "TASTI FILE");
  settextstyle(SMALL_FONT, 0, 4);
  outtextxy(13, 135, "Nuovo            F5");
  outtextxy(13, 145, "Apri             F3");
  outtextxy(13, 155, "Salva            F2");
  outtextxy(13, 165, "Salve con nome   F4");
  settextstyle(DEFAULT_FONT, 0, 1);
  outtextxy(25, 202, "TASTI PENNELLO");
  settextstyle(SMALL_FONT, 0, 4);
  outtextxy(0, 215, "Freccie: Muovi cursore");
  outtextxy(0, 225, "PagUp  : Muovi alto-destra");
  outtextxy(0, 235, "PagDown: Muovi basso-destra");
  outtextxy(0, 245, "End  : Muovi basso-sinistra");
  outtextxy(0, 255, "Home : Muovi alto-sinistra");
  outtextxy(0, 265, "ALT+tasti : Disegna");
  outtextxy(0, 275, "<Invio> : Scrivi pixel");
  outtextxy(0, 285, "TAB    : Posiziona cursore");
  outtextxy(1, 303, "F1    : Help Tasti Funzioni");
  settextstyle(DEFAULT_FONT, 0, 1);
  outtextxy(60, 329, "MOUSE");
  settextstyle(SMALL_FONT, 0, 4);
  outtextxy(1, 340, "Tasto sinistro : Disegna");

  settextstyle(DEFAULT_FONT, 0, 1);
  for(i=0; i<16; i++)                 /* set colori */
   {
    setfillstyle(1, i);
    bar3d(i*40, 450, (i*40)+39, 479, 0, 0);
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }
  for(i=0; i<12; i++)                 /* set stili */
   {
    setfillstyle(i, 15);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 395, nc);
   }
 }  /* fine screen */

/* Pone tutte le variabili del programma allo stato iniziale */
void repaint()
 {
  cleardevice();     /* reset variabili */
  setcol = 15;
  setbkcolor(13);
  curcol = 15;
  screen();
  x = 320;
  y = 240;
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  outtextxy(320, 375, "Senza Titolo");
  settextjustify(LEFT_TEXT, TOP_TEXT);
  filename[1] = '';
  putpixel(x, y, curcol);
  oldc = 0;
 }  /* fine repaint */

/* Visualizza un Help sulle funzioni del programma */
void help()
 {
  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(220, 1, "HELP");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "0: Scegli il colore del pennello");
  outtextxy(10, 40, "1: Scegli il colore del background");
  outtextxy(10, 50, "2: Riempi spazio");
  outtextxy(10, 60, "3: Disegna Linea");
  outtextxy(10, 70, "4: Disegna Rettangolo");
  outtextxy(10, 80, "5: Disegna Rettangolo Colorato");
  outtextxy(10, 90, "6: Disegna Cerchio");
  outtextxy(10, 100, "7: Disegna Ellisse e Archi");
  outtextxy(290, 30, "8: Disegna Cerchi colorati");
  outtextxy(290, 40, "9: Scrivi Testo");
  outtextxy(290, 50, "Ins: Seleziona Area");
  outtextxy(290, 60, "ALT + Ins: Incolla");
  outtextxy(290, 90, "Premi un tasto");
  outtextxy(290, 100, "per continuare");
  getch();
  setfillstyle(1, 8);   /* pulizia scritte */
  bar(0, 0, 500, 115);
 }    /* fine help */

/* Salva la bitmap su un file (con l'estensione .TPC), viene utilizzata una struttura di 1 byte */
/* che memorizza due pixel contemporaneamte, divisi in due parti di 4 bit                       */
void save()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; /* memorizza primo pixel nei primi 4 bit  */
	  unsigned char col2 : 4; /* memorizza il secondo negli altri 4 bit */
	 }  color;
  int xi, yi;                /* indici di x ed y */
  int ctrl;		     /* controllo input stringa */
  char *fileold;             /* memorizza nome file vecchio in caso di errore */

  setcolor(15);			/* stampa messaggi sullo schermo */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SALVA DISEGNO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Inserisci nome file");
  for(i=2; i<=10; i++)  { gotoxy(i, 4); printf(" "); }   /* rettangolo */
  rectangle(7, 47, 80, 64);
  gotoxy(2, 4);
  strcpy(fileold, filename);        /* memorizza il nome del file precedente */
  ctrl = getstring(filename, 8);    /* input di una stringa di massimo 8 caratteri */

  if(ctrl == 0)    /* eventuale uscita */
   {
     strcpy(filename, fileold);    /* ripristino nome file */
     setfillstyle(1, 8);           /* pulizia scritte */
     bar(0, 0, 500, 100);
     setcolor(setcol);
     return;
   }

  filename = strupr(filename);    /* trasforma tutti i caratteri in maiuscolo */
  strcat(filename, ".TPC");       /* appende alla stringa l' estensione .TPC */
  outtextxy(10, 95, "Salvataggio in corso ...");
  putpixel(x, y, oldc);         /* cancella cursore */
  fp = fopen(filename,"wb");    /* apertura file in scrittura */
  for(yi=120; yi<=360; yi++) /* ciclo for per la y */
    for(xi=160; xi<=478; xi=xi+2) /* ciclo for per la x */
     {
      color.col1 = getpixel(xi, yi); /* memorizza nei primi 4 bit di color */
      color.col2 = getpixel(xi+1, yi); /* memorizza nei secondi 4 bit */
      fwrite(&color, sizeof(color), 1, fp); /* scrive l'intero byte in un file */
     }
  setfillstyle(1, 8);      /* pulizia scritte */
  bar(0, 0, 500, 110);
  bar(248, 369, 390, 385);
  settextjustify(CENTER_TEXT, CENTER_TEXT);  /* visualizzazione nome file */
  outtextxy(320, 375, filename);
  settextjustify(LEFT_TEXT, TOP_TEXT);
  putpixel(x, y, curcol);      /* visualizzazione cursore */
  setcolor(setcol);
 }  /* fine save */

/* Salva la bitmap senza chiedere il nome del file su cui salvare, ma se la bitmap */
/* Š senza nome esegue la funzione save()					   */
void savenow()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; /* memorizza primo pixel nei primi 4 bit  */
	  unsigned char col2 : 4; /* memorizza il secondo negli altri 4 bit */
	 }  color;
  int xi,yi;                   /* indici di x ed y */

  if(filename[1] == '')  /* se il disegno Š senza nome esegue la funzione save() */
    save();
  else
   {
    setcolor(15);
    outtextxy(5, 5, "Salvataggio in corso ...");
    setcolor(setcol);
    putpixel(x, y, oldc);
    fp = fopen(filename,"wb");
    for(yi=120; yi<=360; yi++)
      for(xi=160; xi<=478; xi=xi+2)
       {
	color.col1 = getpixel(xi, yi); /* memorizza nei primi 4 bit di color */
	color.col2 = getpixel(xi+1, yi); /* memorizza nei secondi 4 bit */
	fwrite(&color, sizeof(color), 1, fp); /* scrive l'intero byte su file */
       }
   }
  putpixel(x, y, curcol);  /* visualizzazione cursore e pulizia scritte */
  setfillstyle(1, 8);
  bar(0, 0, 200, 30);
 }  /* fine savenow */

/* Carica una bitmap da un file, viene sempre utilizzata la stessa struttura color */
/* utilizzata in save() e savenow()						   */
void load()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; /* memorizza primo pixel nei primi 4 bit  */
	  unsigned char col2 : 4; /* memorizza il secondo negli altri 4 bit */
	 }  color;
  int xi, yi;               /* indici di x ed y */
  int ctrl;                 /* controllo input da tastiera */
  char *fileold;            /* memorizza nome file vecchio in caso di errore */

  setcolor(15);           /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "APRI DISEGNO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Inserisci nome file");
  for(i=2; i<=10; i++)  { gotoxy(i, 4); printf(" "); }  /* rettangolo */
  rectangle(7, 47, 80, 64);
  gotoxy(2, 4);
  strcpy(fileold, filename);      /* memorizza il nome del file precedente */
  ctrl = getstring(filename, 8);  /* accetta in input una stringa di MAX 8 caratteri */

  if(ctrl == 0)        /* eventuale uscita */
    {
     strcpy(filename, fileold);  /* ripristino nome file */
     setfillstyle(1, 8);         /* pulizia scritte */
     bar(0, 0, 500, 100);
     setcolor(setcol);
     return;
    }

  filename = strupr(filename);  /* trasforma tutti i caratteri in maiuscolo */
  strcat(filename, ".TPC");    /* appende alla stringa l'estensione .TPC */
  setfillstyle(1, 8);     /* pulizia scritte */
  bar(0, 0, 500, 100);
  fp = fopen(filename, "rb");  /* apertura file in lettura */
  if(fp != NULL)
   {
    cleardevice();     /* pulizia e ripristino schermo programma */
    screen();
    for(yi=120; yi<=360; yi++)   /* ciclo for per la y */
      for(xi=160; xi<=478; xi=xi+2)  /* ciclo for per la x */
       {
	fread(&color, sizeof(color), 1, fp);  /* leggi il byte sul file */
	putpixel(xi, yi, color.col1);   /* stampa su video il primo pixel */
	putpixel(xi+1, yi, color.col2); /* stampa su video il secondo pixel */
       }
    oldc = getpixel(x, y);     /* memorizzazione del colore del pixel occupato dal cursore */
    putpixel(x, y, curcol);    /* visualizzazione del cursore */
    settextjustify(CENTER_TEXT, CENTER_TEXT); /* visualizzazione nome file */
    outtextxy(320, 375, filename);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setfillstyle(1, 8);    /* pulizia scritte */
    bar(0, 0, 500, 100);
    setcolor(setcol);
   }
  else     /* se il file non esiste */
   {
    strcpy(filename, fileold);   /* ripristino nome file precedente */
    outtextxy(5, 5, "Il file non esiste");    /* visualizza messaggi */
    outtextxy(5, 15, "Premi un tasto per continuare");
    getch();
    setfillstyle(1, 8);     /* pulizia scritte */
    bar(0, 0, 500, 100);
    setcolor(setcol);
   }
 }  /* fine load */

/* Cambia il colore del pennello utilizzando la funzione int choosecolor(int *), una */
/* volta scelto il colore del pennello viene anche modificato il colore degli stili  */
/* in basso allo schermo							     */
void colorpen()
 {
  char nc[5];             /* stringa per stampa del numero del colore */
  int cont;   		  /* variabile per la scelta del colore */
  int ctrl;		  /* controllo */

  setcolor(15);		/* stampa messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SCEGLI COLORE PENNELLO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Utilizza le frecce direzionali per scegliere il colore");
  outtextxy(10, 40, "e premi <Invio>");
  outtextxy(10, 50, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per non scegliere");

  ctrl = choosecol(&cont);   /* scelta del colore */

  setfillstyle(1, 8);    /* pulizia scritte */
  bar(0, 0, 500, 100);

  setcolor(15);
  if(ctrl == 0)    /* se Š stato premuto ESC in choosecol */
   {
    for(i=0; i<12; i++)         /* ripristino set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
      sprintf(nc,"%d  ",i);
     }
    setcolor(setcol);       /* ripristino colore pennello */
    return;
   }

  setcol = cont;         /* assegna il colore del pennello al volore di cont */
  setcolor(15);
  setfillstyle(1, setcol);
  bar3d(503, 49, 624, 76, 0, 0);   /* set stili con il colore setcol */
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setcolor(setcol);
  putpixel(x, y, curcol);   /* visualizzazione cursore */
 }  /* fine colorpen */

/* Cambia il colore del background utilizzando la funzione int choosecolborde(int *)  */
/* inoltre se Š stato scelto un background molto chiaro, cambia il colore del cursore */
/* in nero 									      */
void background()
 {
  int cont;   		  /* variabile per la scelta del colore */
  int ctrl;		  /* controllo */

  setcolor(15);		/* stampa messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SCEGLI COLORE BACKGROUND");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Utilizza le frecce direzionali per scegliere il colore");
  outtextxy(10, 40, "e premi <Invio>");
  outtextxy(10, 50, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per non scegliere");

  ctrl = choosecolborde(&cont);  /* scelta del background */

  setfillstyle(1, 8);    /* pulizia scritte */
  bar(0, 0, 500, 100);
  setcolor(setcol);

  if(ctrl == 0)     /* se Š stato premuto ESC in choosecolborde ritorna al main */
    return;

  bkcol = cont;     /* pone il colore del background uguale a cont */
  setbkcolor(bkcol);  /* setta colore background sullo schermo */
  if(bkcol == 10 || bkcol == 11 || bkcol == 14 || bkcol == 15)  /* se il colore del background Š troppo */
    curcol = 1;                                                 /* chiaro il colore del cursore Š nero  */
  else
    curcol = 15;

  setcolor(15);	      /* modifica colore rettangolo coordinate cursore */
  setfillstyle(1, bkcol);
  bar3d(507, 13, 620, 32, 0, 0);
  setcolor(setcol);

  putpixel(x, y, curcol);    /* visualizzazione cursore */
 }   /* fine background */

/* Riempie spazi chiusi. Dopo aver scelto il colore e lo stile bisogna indicare anche        */
/* il colore del bordo dello spazio chiuso, se viene indicato un colore sbagliato tutta      */
/* la lavagna verr… riempita (meno gli spazi vuoti racchiusi dal colore del bordo scelto, se */
/* ci sono), in questo caso per evitare che venga scritto anche al di fuori della lavagna,   */
/* viene settata una finestra grafica dalle dimensione della lavagna (320 * 240) dalla       */
/* posizione (160, 120), quindi per avere il punto di riempimento bisogna diminuire la 	     */
/* posizione x del cursore di 160 e quella y di 120, infine viene cancellata questa finestra */
void paint()
 {
  short int pcolor, pstyle, pborde;  /* colore, stile, colore bordo */
  int cont;   		  /* variabile per la scelta del colore */
  int ctrl;		  /* controllo */

  putpixel(x, y, oldc);   /* cancella cursore sullo schermo */

  setcolor(15);           /* stampa messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DIPINGI SPAZIO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Scegli il colore con cui vuoi colorare");
  outtextxy(10, 65, "Premi ESC per smettere");

  ctrl = choosecol(&cont);  /* scelta del colore */

  if(ctrl == 0)    /* se Š stato premuto ESC in choosecol */
   {
    for(i=0; i<12; i++)        /* ripristino set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);      /* pulizia scritte */
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);  /* visualizza cursore */
    setcolor(setcol);
    return;
   }

  pcolor = cont;          /* assegna a pcolor il valore di cont */

  setcolor(15);    /* stampa messaggio */
  outtextxy(10, 40, "Scegli lo stile con cui vuoi colorare");

  ctrl = choosestyle(&cont);   /* scelta dello stile */

  if(ctrl == 0)     /* se Š stato premuto ESC in choosestyle */
   {
    for(i=0; i<12; i++)         /* ripristino set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);      /* pulizia scritte */
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);   /* visualizzazione cursore */
    setcolor(setcol);       /* setta il colore del pennello */
    return;
   }

  pstyle = cont;   /* assegna a pstyle il valore di cont */

  setcolor(15);   /* stampa messaggio */
  outtextxy(10, 50, "Inserisci il colore del bordo della figura");

  ctrl = choosecolborde(&cont); /* scelta colore bordo */

  if(ctrl == 0)     /* se viene premuto ESC in choosecolborde */
   {
    for(i=0; i<12; i++)            /* ripristino set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);    /* pulizia scritte */
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);  /* visualizzazione cursore */
    setcolor(setcol);
    return;
   }

  pborde = cont;   /* assegna a pborde il valore di cont */
  setcolor(15);

  setfillstyle(pstyle, pcolor);    /* setta lo stile di riempiemto */
  setviewport(160, 120, 480, 360, 1); /* setta finestra grafica per evitare scritture fuori dalla lavagna */
  floodfill(x-160, y-120, pborde); /* riempimento definitivo (posizione diminuita a causa di viewport) */
  setviewport(0, 0, 639, 479, 1);  /* annullamento finestra grafica */
  for(i=0; i<12; i++)         /* ripristino set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setfillstyle(1, 8);    /* pulizia scritte */
  bar(0, 0, 500, 100);
  setcolor(setcol);
  oldc = getpixel(x, y);   /* memorizzazione del colore occupato dal cursore */
  putpixel(x, y, curcol);  /* visualizzazione cursore */
 }  /* fine paint */

/* Traccia una linea. Per tracciare una linea viene settata la modalit… di scrittura */
/* delle linee in XOR; in modo che ogni volta che viene disegnata una linea, viene   */
/* prima eseguita la XOR di ogni pixel della linea con i pixel occupati dalla linea. */
/* In questo modo se tracciamo una linea in quest… modalita e subito dopo viene      */
/* tracciata un' altra linea dalle stesse coordinate, la linea viene cancella e i    */
/* pixel occupati dalla linea verranno ripristinati.				     */
/* Per spostare il secondo punto con tasti della tastiera viene utilizzata la        */
/* funzione movecur(int *, int *).								     */
/* Prima di scrivere la linea definitivamente viene ripristinata la modalit… di      */
/* scrittura normale.								     */
void dline()
 {
  int x2, y2;       /* coordinate secondo punto */
  char ch;          /* variabile di input */

  setcolor(15);          /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA LINEA");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per tracciare la linea e premi <Invio>");
  outtextxy(10, 40, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per smettere");

  x2 = x;     /* pone le coordinate del secondo punto uguale alla posizione del cursore */
  y2 = y;

  setcolor(15);                       /* quadrati posizione secondo punto */
  setfillstyle(1, 13);
  bar3d(503, 89, 624, 116, 0, 0);
  setfillstyle(1, bkcol);
  bar3d(507, 93, 620, 112, 0, 0);
  gotoxy(65, 7);
  printf("x=%d ; y=%d", x2, y2);

  setcolor(setcol);
  putpixel(x, y, oldc);  /* nasconde cursore */
  setwritemode(XOR_PUT);  /* setta la modalit… di scrittura delle linee in XOR */
  line(x, y, x2, y2);    /* scrive prima linea */
  while(ch != 13 && ch != ESC && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    mouse.Position();  /* legge la posizione del mouse */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      line(x, y, x2, y2);   /* cancella la linea precedente */
      x2 = mouse.xPos();    /* viene assegnato al secondo punto la posizione del mouse */
      y2 = mouse.yPos();
      line(x, y, x2, y2);   /* disegna la linea */
     }

    ch = -1;		/* pone ch = -1 per evitare errori */
    if(kbhit())        /* se viene premuto un tasto dalla tastiera */
      ch = getch();
    if(ch == 0)    /* se viene premuto un tasto speciale (come i tasti cursore) */
     {
      ch = getch();   /* doppia lettura del tasto per evitare che altri tasti eseguono una stessa operazione */
      line(x, y, x2, y2);     /* cancella la linea precedente */
      movecur(&x2, &y2, ch);  /* sposta x2 e y2 secondo ch */
      line(x, y, x2, y2);     /* traccia la linea nella nuova posizione */
      mouse.Move(x2, y2);     /* muove anche il cursore del mouse nella posizione del secondo punto */
     }

    gotoxy(65, 7);		          /* stampa coordinate x2, y2 */
    printf("x=%d ; y=%d", x2, y2);
   }
  if(ch == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON); /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }

  setfillstyle(1, 8);      /* pulizia scritte */
  bar(0, 0, 450, 100);
  bar(503, 89, 624, 116);

  if(ch == ESC)    /* eventuale uscita */
   {
    setwritemode(XOR_PUT);
    line(x, y, x2, y2);      /* cancella la linea precedente */
    setwritemode(COPY_PUT);  /* ripristina la modalit… di scrittura normale */
    oldc = getpixel(x, y);   /* legge il colore del pixel occupato dal cursore */
    putpixel(x, y, curcol);  /* visualizza il cursore */
    mouse.Move(x, y);        /* sposta il mouse nella posizione del cursore */
    return;		     /* ritorna al main */
   }

  setwritemode(COPY_PUT);  /* ripristina la modalita di scrittura normale */
  line(x, y, x2, y2);      /* scrittura definitiva della linea */

  x = x2;                 /* sposta il cursore nella posizione del secondo punto */
  y = y2;
  mouse.Move(x, y);       /* sposta il cursore del mouse nella posizione del cursore */
  oldc = getpixel(x, y);  /* legge il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol); /* visualizza cursore */
 }  /* fine dline */

/* Traccia un rettangolo. Questa funzione Š simile a line(), invece di una linea viene */
/* tracciato direttamente un rettangolo con la funzione rectangle.		       */
void rect()
 {
  int x2, y2;       /* coordinate secondo punto */
  char ch;          /* variabile di input */

  setcolor(15);         /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA RETTANGOLO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per tracciare il rettangolo e premi <Invio>");
  outtextxy(10, 40, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per smettere");

  x2 = x;      /* pone le coordinate del secondo punto uguale alla posizione del cursore */
  y2 = y;

  setcolor(15);                       /* quadrati posizione cursore */
  setfillstyle(1, 13);
  bar3d(503, 89, 624, 116, 0, 0);
  setfillstyle(1, bkcol);
  bar3d(507, 93, 620, 112, 0, 0);
  gotoxy(65, 7);
  printf("x=%d ; y=%d", x2, y2);

  setcolor(setcol);
  putpixel(x, y, oldc);   /* nasconde cursore */
  setwritemode(XOR_PUT);   /* setta la modalit… di scrittura delle linee in XOR */
  rectangle(x, y, x2, y2);  /* scrive primo rettangolo */
  while(ch != 13 && ch != ESC && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    mouse.Position();  /* legge la posizione del mouse */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      rectangle(x, y, x2, y2); /* cancella il rettangolo precedente */
      x2 = mouse.xPos();       /* viene assegnato al secondo punto la posizione del mouse */
      y2 = mouse.yPos();
      rectangle(x, y, x2, y2); /* disegna il rettangolo nella nuova posizione */
     }

    ch = -1;	      /* pone ch = -1 per evitare errori */
    if(kbhit())      /* se viene premuto un tasto dalla tastiera */
      ch = getch();
    if(ch == 0)      /* se viene premuto un tasto speciale (come i tasti cursore) */
     {
      ch = getch();  /* doppia lettura del tasto per evitare che altri tasti eseguono una stessa operazione */
      rectangle(x, y, x2, y2); /* cancella il rettangolo precedente */
      movecur(&x2, &y2, ch);   /* sposta x2 e y2 secondo ch */
      rectangle(x, y, x2, y2); /* traccia il rettangolo nella nuova posizione */
      mouse.Move(x2, y2);      /* muove anche il cursore del mouse nella posizione del secondo punto */
     }

    gotoxy(65, 7);		          /* stampa coordinate x2, y2 */
    printf("x=%d ; y=%d", x2, y2);
   }
  if(ch == -1)    /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }

  setfillstyle(1, 8);      /* cancella messaggi */
  bar(0, 0, 450, 100);
  bar(503, 89, 624, 116);

  if(ch == ESC)        /* eventuale escita */
   {
    setwritemode(XOR_PUT);
    rectangle(x, y, x2, y2);  /* cancella il rettangolo precedente */
    setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
    putpixel(x, y, curcol);   /* legge il colore del pixel occupato dal cursore */
    mouse.Move(x, y);         /* visualizza il cursore */
    return;                   /* sposta il mouse nella posizione del cursore */
   }

  setwritemode(COPY_PUT);   /* ripristina la modalita di scrittura normale */
  rectangle(x, y, x2, y2);  /* scrittura definitiva del rettangolo */

  x = x2;                 /* sposta il cursore nella posizione del secondo punto */
  y = y2;
  mouse.Move(x, y);       /* sposta il cursore del mouse nella posizione del cursore */
  oldc = getpixel(x, y);  /* legge il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol); /* visualizza il cursore */
 }  /* fine rect */

/* Traccia un rettangolo e lo riempe di un colore e di uno stile scelti dopo averlo */
/* tracciato. Per tracciare il rettangolo e scegliere il colore e lo stile vengono  */
/* utilizzate le stesse procedure in rect() e in paint().		            */
void colorect()
 {
  short int rcolor, rstyle;  /* colore e stile del rettangolo */
  int x2, y2;       	     /* coordinate secondo punto */
  int cont;   		     /* variabile per la scelta del colore */
  int ctrl;		     /* controllo */
  char ch;          	     /* variabile di input */

  setcolor(15);      /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA RETTANGOLO COLORATO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Traccia il rettangolo");
  outtextxy(10, 65, "Premi ESC per smettere");

  x2 = x;    /* pone le coordinate del secondo punto uguali a quelle del cursore */
  y2 = y;

  setcolor(15);                       /* quadrati posizione cursore */
  setfillstyle(1, 13);
  bar3d(503, 89, 624, 116, 0, 0);
  setfillstyle(1, bkcol);
  bar3d(507, 93, 620, 112, 0, 0);
  gotoxy(65, 7);
  printf("x=%d ; y=%d", x2, y2);

  setcolor(setcol);
  putpixel(x, y, oldc);   /* nasconde il cursore */
  setwritemode(XOR_PUT);  /* setta la modalit… di scrittura delle linee in XOR */
  rectangle(x, y, x2, y2); /* scrive primo rettangolo */
  while(ch != 13 && ch != ESC && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC o il tasto sinistro del mouse */
   {
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    mouse.Position();  /* legge la posizione del mouse */
    if(mouse.xCount() || mouse.yCount())  /* se viene mosso il mouse */
     {
      rectangle(x, y, x2, y2);  /* cancella rettangolo precedente */
      x2 = mouse.xPos();        /* viene assegnato al secondo punto la posizione del mouse */
      y2 = mouse.yPos();
      rectangle(x, y, x2, y2);  /* traccia rettangolo nella nuova posizione */
     }

    ch = -1;	    /* pone ch = -1 per evitare errori */
    if(kbhit())       /* se viene premuto un tasto */
      ch = getch();
    if(ch == 0)     /* se viene premuto un tasto speciale (come i tasti cursore) */
     {
      ch = getch();  /* doppia lettura del tasto per evitare che altri tasti eseguono una stessa operazione */
      rectangle(x, y, x2, y2); /* cancella il rettangolo precedente */
      movecur(&x2, &y2, ch);   /* sposta x2 e y2 secondo ch */
      rectangle(x, y, x2, y2); /* traccia il rettangolo nella nuova posizione */
      mouse.Move(x2, y2);      /* muove anche il cursore del mouse nella posizione del secondo punto */
     }

    gotoxy(65, 7);		          /* stampa coordinate x2, y2 */
    printf("x=%d ; y=%d", x2, y2);
   }
  if(ch == -1)    /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }

  setfillstyle(1, 8);     /* cancella messaggi */
  bar(503, 89, 624, 116);
  mouse.Move(x, y);      /* sposta mouse nella posizione del cursore */

  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);  /* cancella rettangolo precedente */
    setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
    bar(0, 0, 500, 100);      /* cancella messaggi */
    putpixel(x, y, curcol);   /* visualizza cursore */
    return;                   /* ritorna la main */
   }

  setcolor(15);
  setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
  outtextxy(10, 40, "Scegli il colore");  /* visualizza messaggio */

  ctrl = choosecol(&cont);   /* scelta del colore */

  if(ctrl == 0)          /* eventuale uscita */
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);  /* cancella rettangolo precedente */
    setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
    setcolor(15);
    for(i=0; i<12; i++)               /* ripristina set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    putpixel(x, y, curcol);   /* visualizza cursore */
    setfillstyle(1, 8);       /* cancella messaggi */
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;                   /* ritorna al main */
   }

  rcolor = cont;     /* assegna a rcolor il valore di cont */

  setcolor(15);
  setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
  outtextxy(10, 50, "Scegli lo stile");  /* visualizza messaggio */

  ctrl = choosestyle(&cont);  /* scelta stile */

  if(ctrl == 0)     /* eventuale uscita */
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);  /* cancella rettangolo precedente */
    setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
    setcolor(15);
    for(i=0; i<12; i++)               /* ripristina set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    putpixel(x, y, curcol);   /* visualizza cursore */
    setfillstyle(1, 8);       /* cancella messaggi */
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;                   /* ritorna al main */
   }

  rstyle = cont;      /* assegna a rstyle il valore di cont */

  setwritemode(COPY_PUT);
  setcolor(15);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setcolor(setcol);   /* setta il colore */
  setfillstyle(rstyle, rcolor);  /* setta lo stile di riempimento */
  bar3d(x, y, x2, y2, 0, 0);   /* stampa definitiva del rettangolo colorato */

  setfillstyle(1, 8);     /* cancella messaggi */
  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);
  x = x2;       /* sposta il cursore nella posizione del secondo punto */
  y = y2;
  mouse.Move(x, y);      /* sposta il mouse nella posizione del cursore */
  oldc = getpixel(x, y);   /* memorizza il colore del pixel occupato dal mouse */
  putpixel(x, y, curcol);  /* visualizza il cursore */
 }   /* fine colorect */

/* Disegna un cerchio. Per poter regolare il cerchio, anche in questa funzione viene         */
/* settata la modalit… di scrittura in XOR con la funzione setwritemode (come in dline())    */
/* e utilizziamo una finestra grafica (come in paint()). Le funzioni del Turbo C++ per       */
/* disegnare cerchi, ellissi, ed archi non eseguono la XOR con i pixel che occupano, quindi  */
/* per tracciare il cerchio viene eseguito un ciclo for 0 a 6.28 in cui viene calcolato il   */
/* seno per la x e il coseno per la y e questi due valori vengono moltiplicati per il raggio */
/* e addizionati rispettivamente alla posizione x ed y del cursore; alla fine si otterr… il  */
/* cerchio, ma per la stampa definitiva del cerchio viene utilizzata la funzione base del    */
/* Turbo C++ che esegue questo compito, la funzione circle(int, int, int)  (questo perchŠ il */
/* cerchio tracciato con il ciclo for non Š corretto).					     */
void circ()
 {
  double n;       /* angolo del seno e del coseno per regolare il cerchio */
  short int r;    /* raggio del cerchio */
  char setr;      /* variabile di input per regolare il raggio */
  char rstr[15];  /* stringa per la stampa del raggio */

  setcolor(15);          /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA CERCHIO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa le freccie direzionali per regolare il raggio");
  outtextxy(10, 40, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per smettere");

  setwritemode(XOR_PUT);   /* setta la modalit… di scrittura delle linee in XOR */
  r = 1;                   /* pone il raggio inizialmente uguale ad 1 */
  setcolor(15);            /* stampa raggio (con la funzione outtextxy) */
  setfillstyle(1, 8);
  sprintf(rstr, "R = %d", r);
  outtextxy(545, 90, rstr);
  setviewport(160, 120, 480, 360, 1);  /* setta una finestra grafica dalle dimensione della lavagna */

  setcolor(setcol);
  for(n=0; n<6.28; n=n+0.01)	/* ciclo for per la stampa del cerchio */
    line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));
  while(setr != ESC && setr != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    setviewport(160, 120, 480, 360, 1); /* setta di nuovo la finestra grafica */
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      for(n=0; n<6.28; n=n+0.01)     /* cancella il cerchio precedente */
	line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));
      r = mouse.xPos() - x;      /* regola il raggio secondo la posizione x del mouse */
      if(r < 0)  r = r * (-1);   /* se il risultato dell'operazione precedente Š negativo, viene trasformato in positivo */
      for(n=0; n<6.28; n=n+0.01)     /* scrive il cerchio nella nuova posizione */
	line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));
     }

    setr = -1;     /* pone setr = -1 per evitare errori */
    if(kbhit())    /* se viene premuto un tasto dalla tastiera */
      setr = getch();
    for(n=0; n<6.28; n=n+0.01)   /* cancella il cerchio precedente */
      line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));
    if(setr == 0)   /* se viene premuto un tasto speciale (come i tasti cursore) */
     {
      setr = getch();  /* doppia lettura per evitare che altri tasti eseguano la stessa operazione */
      if(setr == LEFT)             /* freccia a sinistra */
       {
	r --;
	if(r == 0) r = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	r ++;
	if(r > 220)
	  r--;
       }
      if(setr == DOWN)             /* freccia in giu */
       {
	r = r - 10;
	if(r <= 0) r = 1;
       }
      if(setr == UP)               /* freccia in su */
       {
	r = r + 10;
	if(r > 220)
	  r = r - 10;
       }
     }
    for(n=0; n<6.28; n=n+0.01)      /* stampa del cerchio nella nuova posizione */
      line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));

    setviewport(0, 0, 639, 479, 1); /* annulla la finestra grafica per la stampa del raggio */
    setcolor(15);
    bar(540, 85, 605, 100);
    sprintf(rstr, "R = %d", r);
    outtextxy(545, 90, rstr);
    setcolor(setcol);
   }
  if(setr == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Move(x, y);   /* sposta il mouse nella posizione del cursore */

  bar(540, 85, 605, 100);  /* cancella messaggi */
  bar(0, 0, 450, 100);

  setviewport(160, 120, 480, 360, 1);  /* setta la finestra grafica */
  for(n=0; n<6.28; n=n+0.01)        /* cancella il cerchio */
    line((x-160)+r*sin(n), (y-120)+r*cos(n), (x-160)+r*sin(n), (y-120)+r*cos(n));
  setwritemode(COPY_PUT);    /* ripristina la modalit… di scrittura normale */

  if(setr == ESC)         /* eventuale uscita */
   {
    setviewport(0, 0, 639, 479, 1);   /* annulla la finestra grafica */
    return;			      /* ritorna al main */
   }

  circle(x-160, y-120, r);   /* stampa definitiva e regolare del cerchio */
  setviewport(0, 0, 639, 479, 1);  /* annulla la finestra grafica */
  putpixel(x, y, curcol);    /* visualizza cursore */
 }  /* fine circle */

/* Disegna un ellisse o un arco. La traccia dell'ellisse viene eseguita con le stesse */
/* caratteristiche di circ(), unica differenza Š un numero maggiore di variabili da   */
/* gestire: il raggio x dell'ellisse, il raggio y, l'angolo iniziale, l'angolo finale */
/* e una flag che indica la direzione della traccia dell'arco			      */
void ellip()
 {
  double sang, eang;  /* angolo iniziale e finale dell'arco */
  double n;           /* indice per la stampa dell'arco */
  short int swap;     /* scambia la traccia dell'arco da sang a eang e viceversa */
  int xr, yr;         /* raggio di x e raggio di y */
  char setr;          /* variabile di input per regolare i raggi */
  char rstr[15];      /* stringa per la stampa dei raggi e degli angoli */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA ELLISSI E ARCHI");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i seguenti tasti");
  outtextxy(10, 40, "Freccie direzionali : Regolano i raggi x ed y di 1 pixel");
  outtextxy(10, 50, "ALT + Freccie : Regolano i raggi x ed y di 10 pixel");
  outtextxy(10, 60, "Mouse : Regola i raggi x ed y");
  outtextxy(10, 70, "PagUp - PagDown - Home - End : Regolano gli angoli di un arco");
  outtextxy(10, 80, "Insert : Scambia la traccia dell' arco");
  outtextxy(10, 95, "Premi ESC per smettere");

  setwritemode(XOR_PUT);
  xr = 1;       /* inizializza variabili */
  yr = 1;
  sang = 0;
  eang = 6.28;
  swap = 0;
  setcolor(15);                     /* stampa messaggi */
  setfillstyle(1, 8);
  sprintf(rstr, "Rx = %d", xr);
  outtextxy(545, 85, rstr);
  sprintf(rstr, "Ry = %d", yr);
  outtextxy(545, 95, rstr);
  sprintf(rstr, "à = %1.0fø", sang*360/6.28);
  outtextxy(545, 105, rstr);
  sprintf(rstr, "á = %1.0fø", eang*360/6.28);
  outtextxy(545, 115, rstr);

  setviewport(160, 120, 480, 360, 1);  /* finestra grafica */
  setcolor(setcol);
  for(n=sang; n<eang; n=n+0.01)        /* visualizza ellisse iniziale */
    line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	 (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
  while(setr != ESC && setr != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    setviewport(160, 120, 480, 360, 1); /* setta di nuovo la finestra grafica */
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      if(swap == 0)      /* cancella l'ellisse o l'arco precedente */
	for(n=sang; n<eang; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      else
	for(n=eang; n<sang+6.28; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      xr = mouse.xPos() - x;
      if(xr < 0)  xr = xr * (-1);
      yr = mouse.yPos() - y;
      if(yr < 0)  yr = yr * (-1);
      if(swap == 0)      /* traccia l'arco da sang a eang */
	for(n=sang; n<eang; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      else               /* traccia l'arco da eang a sang */
	for(n=eang; n<sang+6.28; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
     }

    setr = -1;
    if(kbhit())        /* se viene premuto un tasto */
      setr = getch();
    if(setr == 0)
     {
      setr = getch();
      if(swap == 0)
	for(n=sang; n<eang; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      else
	for(n=eang; n<sang+6.28; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      if(setr == LEFT)             /* freccia a sinistra */
       {
	xr --;
	if(xr == 0) xr = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	xr ++;
	if(xr > 220)
	  xr--;
       }
      if(setr == DOWN)             /* freccia in giu */
       {
	yr --;
	if(yr == 0) yr ++;
       }
      if(setr == UP)               /* freccia in su */
       {
	yr ++;
	if(yr > 220)
	  yr --;
       }
      if(setr == -101)             /* ALT + sinistra */
       {
	xr = xr - 10;
	if(xr <= 0) xr = 1;
       }
      if(setr == -99) 		   /* ALT + destra */
       {
	xr = xr + 10;
	if(xr > 220)
	  xr = xr - 10;
       }
      if(setr == -96)              /* ALT + giu */
       {
	yr = yr - 10;
	if(yr <= 0) yr = 1;
       }
      if(setr == -104)		   /* ALT + su */
       {
	yr = yr + 10;
	if(yr > 220)
	  yr = yr - 10;
       }
      if(setr == PAGUP)            /* tasto PagUp */
       {
	sang = sang + 0.26;
	if(sang > eang+0.10) sang = sang - 0.26;
       }
      if(setr == PAGDN)            /* tasto PagDown */
       {
	sang = sang - 0.26;
	 if(eang > sang+6.28+0.10) sang = sang + 0.26;
       }
      if(setr == HOME)             /* tasto Home */
       {
	eang = eang - 0.26;
	if(eang < sang-0.10) eang = eang + 0.26;
       }
      if(setr == END)              /* tasto End */
       {
	eang = eang + 0.26;
	if(sang < eang-6.28-0.10) eang = eang - 0.26;
       }
      if(setr == 82)		   /* tasto Insert */
       {
	if(swap == 0)
	  swap = 1;
	else
	  swap = 0;
       }
      if(swap == 0)      /* traccia l'arco da eang a sang */
	for(n=sang; n<eang; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
      else               /* traccia l'arco da eang a sang */
	for(n=eang; n<sang+6.28; n=n+0.01)
	  line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	       (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
     }

    setviewport(0, 0, 639, 479, 1); /* cancella la finestra grafica per la stampa dei messaggi */
    setcolor(15);
    bar(540, 85, 619, 123);
    sprintf(rstr, "Rx = %d", xr);
    outtextxy(545, 85, rstr);
    sprintf(rstr, "Ry = %d", yr);
    outtextxy(545, 95, rstr);
    sprintf(rstr, "à = %1.0fø", sang*360/6.28);
    outtextxy(545, 105, rstr);
    sprintf(rstr, "á = %1.0fø", eang*360/6.28);
    outtextxy(545, 115, rstr);
    setcolor(setcol);
   }
  if(setr == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Move(x, y);        /* muove il mouse nella posizione del cursore */
  bar(540, 85, 619, 123);
  bar(0, 0, 500, 110);
  mouse.Move(x, y);

  setviewport(160, 120, 480, 360, 1);
  if(swap == 0)            /* cancella ellisse tracciato con il ciclo for */
    for(n=sang; n<eang; n=n+0.01)
	line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	     (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));
  else
    for(n=eang; n<sang+6.28; n=n+0.01)
	line((x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2),
	     (x-160)+xr*sin(n+3.14/2), (y-120)+yr*cos(n+3.14/2));

  if(setr == ESC)      /* se Š stato premuto ESC */
   {
    setviewport(0, 0, 639, 479, 1);   /* cancella la finestra grafica */
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);      /* visualizza cursore */
    setcolor(setcol);
    return;
   }

  setwritemode(COPY_PUT);  /* stampa definita dell'ellisse o dell'arco utilizzando la funzione standard */
  if(swap == 0)     /* traccia l'arco da sang a eang */
    ellipse(x-160, y-120, sang*360/6.28, eang*360/6.28, xr, yr);
  else              /* traccia l'arco da eang a sang */
    ellipse(x-160, y-120, eang*360/6.28, sang*360/6.28, xr, yr);
  setviewport(0, 0, 639, 479, 1);   /* cancella finestra grafica */
  putpixel(x, y, curcol);       /* visualizza cursore */
  setcolor(setcol);
 }     /* fine ellip */

/* Disegna un ellisse colorato. Per tracciare l'ellisse vengono eseguiti gli stessi */
/* procedimenti di circ() ed ellip(), quindi viene scelto il colore con la funzione */
/* int choosecol(int *) ed infine lo stile con la funzione int choosestyle(int *)   */
void colorcirc()
 {
  double n;                 /* indice per la visualizzazione dell'ellisse */
  short int xr, yr;         /* raggio x ed y dell'ellisse */
  short int estyle, ecolor; /* stile e colore dell'ellisse */
  char setr;                /* variabile di input per regolare il raggio */
  char rstr[15];            /* stringa per la stampa del raggio */
  int cont;   		    /* variabile per la scelta del colore */
  int ctrl;		    /* controllo */

  setcolor(15);		    /* stampa messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA CERCHI ED ELLISSI COLORATI");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Freccie direzionali : aumenta/diminuisce di 1 pixel ");
  outtextxy(10, 40, "ALT + Freccie : aumenta/diminuisce di 10 pixel");
  outtextxy(10, 50, "Mouse : regola raggi x ed y");
  outtextxy(10, 85, "Premi ESC per smettere");

  putpixel(x, y, oldc);    /* cancella cursore */
  setwritemode(XOR_PUT);

  xr = 1;          /* inizializza variabili */
  yr = 1;

  setcolor(15);       /* stampa raggi iniziali */
  setfillstyle(1, 8);
  sprintf(rstr, "Rx = %d", xr);
  outtextxy(545, 85, rstr);
  sprintf(rstr, "Ry = %d", yr);
  outtextxy(545, 95, rstr);

  setcolor(setcol);
  setviewport(160, 120, 480, 360, 1);   /* finestra grafica */
  for(n=0; n<6.28; n=n+0.01)  /* ciclo for per la visualizzazione del cerchio iniziale */
    line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	 (x-160)+xr*sin(n), (y-120)+yr*cos(n));
  while(setr != ESC && setr != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    setviewport(160, 120, 480, 360, 1); /* setta di nuovo la finestra grafica */
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      for(n=0; n<6.28; n=n+0.01)     /* cancella l'ellisse precedente */
	line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	     (x-160)+xr*sin(n), (y-120)+yr*cos(n));
      xr = mouse.xPos() - x;
      if(xr < 0)  xr = xr * (-1);
      yr = mouse.yPos() - y;
      if(yr < 0)  yr = yr * (-1);
      for(n=0; n<6.28; n=n+0.01)     /* visualizza l'ellisse */
	line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	     (x-160)+xr*sin(n), (y-120)+yr*cos(n));
     }

    setr = -1;
    if(kbhit())               /* se viene premuto un tasto */
      setr = getch();
    if(setr == 0)
     {
      setr = getch();
      for(n=0; n<6.28; n=n+0.01)   /* cancella l'ellisse precedente */
	line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	     (x-160)+xr*sin(n), (y-120)+yr*cos(n));
      if(setr == LEFT)             /* freccia a sinistra */
       {
	xr --;
	if(xr == 0) xr = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	xr ++;
	if(xr > 320)
	  xr --;
       }
      if(setr == DOWN)             /* freccia in giu */
       {
	yr --;
	if(yr <= 0) yr = 1;
       }
      if(setr == UP)               /* freccia in su */
       {
	yr ++;
	if(yr > 320)
	  yr --;
       }
      if(setr == -101)		/* ALT + sinistra */
       {
	xr = xr - 10;
	if(xr <= 0) xr = 1;
       }
      if(setr == -99)		/* ALT + destra */
       {
	xr = xr + 10;
	if(xr > 320)
	  xr = xr - 10;
       }
      if(setr == -96)  		/* ALT + giu */
       {
	yr = yr - 10;
	if(yr <= 0) yr = 1;
       }
      if(setr == -104)		/* ALT + su */
       {
	yr = yr + 10;
	if(yr > 320)
	  yr = yr - 10;
       }
      for(n=0; n<6.28; n=n+0.01)   /* visualizza l'ellisse */
	line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	     (x-160)+xr*sin(n), (y-120)+yr*cos(n));
     }

    setviewport(0, 0, 639, 479, 1); /* cancella finestra grafica per la stampa delle coordinate */
    setcolor(15);
    bar(540, 85, 610, 110);
    sprintf(rstr, "Rx = %d", xr);
    outtextxy(545, 85, rstr);
    sprintf(rstr, "Ry = %d", yr);
    outtextxy(545, 95, rstr);
    setcolor(setcol);
   }
  if(setr == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Move(x, y);        /* muove il mouse nella posizione del cursore */

  if(setr == ESC)    /* se viene premuto ESC */
   {
    setviewport(160, 120, 480, 360, 1);
    for(n=0; n<6.28; n=n+0.01)         /* cancella cerchio */
      line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	   (x-160)+xr*sin(n), (y-120)+yr*cos(n));
    setviewport(0, 0, 639, 479, 1);   /* cancella la finestra grafica */
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);     /* visualizzazione cursore */
    bar(508, 84, 629, 110);     /* cancella messaggi */
    bar(0, 0, 500, 100);
    return;
   }

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 60, "Scegli il colore");

  ctrl = choosecol(&cont);    /* scelta del colore */

  if(ctrl == 0)      /* se Š stato premuto ESC in choosecol */
   {
    setviewport(160, 120, 480, 360, 1);
    setwritemode(XOR_PUT);
    for(n=0; n<6.28; n=n+0.01)          /* cancella l'ellisse */
      line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	   (x-160)+xr*sin(n), (y-120)+yr*cos(n));
    setviewport(0, 0, 639, 479, 1);   /* cancella la finestra grafica */
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);      /* visualizza il cursore */
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(508, 84, 629, 110);    /* cancella messaggi */
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  ecolor = cont;          /* assegna ad ecolor il valore di cont */

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 70, "Scegli lo stile");

  ctrl = choosestyle(&cont);    /* scelta stile */

  if(ctrl == 0)        /* se viene premuto ESC in choosestyle */
   {
    setviewport(160, 120, 480, 360, 1);
    setwritemode(XOR_PUT);
    for(n=0; n<6.28; n=n+0.01)        /* cancella cerchio */
      line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	   (x-160)+xr*sin(n), (y-120)+yr*cos(n));
    setviewport(0, 0, 639, 479, 1);
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);    /* visualizza cursore */
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);        /* cancella messaggi */
    bar(508, 84, 629, 110);
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  estyle = cont;     /* assegna ad estyle il valore di cont */

  setviewport(160, 120, 480, 360, 1);
  setwritemode(XOR_PUT);
  for(n=0; n<6.28; n=n+0.01)     /* cancella l'ellisse precedente */
    line((x-160)+xr*sin(n), (y-120)+yr*cos(n),
	 (x-160)+xr*sin(n), (y-120)+yr*cos(n));

  setcolor(setcol);
  setfillstyle(estyle, ecolor);  /* stampa definitiva e regolare dell'ellisse */
  fillellipse(x-160, y-120, xr, yr);

  setviewport(0, 0, 639, 479, 1);  /* cancella la finestra grafica */
  setwritemode(COPY_PUT);
  setcolor(15);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }

  oldc = getpixel(x, y);      /* memorizza il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol);     /* visualizza cursore */
  setfillstyle(1, 8);       /* cancella messaggi */
  bar(0, 0, 500, 100);
  bar(508, 84, 629, 110);
  setcolor(setcol);
 }     /* fine colorcirc */

/* Scrive una stringa di testo scegliendo la font, la dimensione, la giustificazione e la     */
/* direzione. Per la scelta delle font e della giustificazione vengono memorizzate in vettori */
/* di puntatori a stringhe i nomi dei file delle font (indispensabile per la funzione         */
/* installuserfont), i nomi delle font, e i possibili allineamenti orizzontali e verticali.   */
/* Quindi con degli indici modificati utilizzando le freccie cursori vengono scelti i vari    */
/* parametri.										      */
void text()
 {
  char *filename[] = {  "Default ", "Bold.chr", "Euro.chr", "Goth.chr",
			"Lcom.chr", "Litt.chr", "Modn.chr", "Sans.chr",
			"Scri.chr", "Simp.chr", "Thin.chr", "Trip.chr",
			"Tscr.chr" };   /* nomi dei file font */
  char *fontname[] = { "Default", "Bold", "Euro", "Goth", "Lcom", "Litt",
		       "Modn", "Sans", "Scri", "Simp", "Thin", "Trip",
		       "Tscr" };        /* nomi dei font */
  char *hjust[] = { "DESTRA",
		    "CENTRATO",
		    "SINISTRA"
		  };           /* allineamenti orizzontali */
  char *vjust[] = { "ALTO",
		    "CENTRATO",
		    "BASSO"
		  };          /* allineamenti verticali */

  char string[60];       /* stringa di input */
  int ctrl;		 /* controllo input da tastiera */
  char sprn[40];         /* stringa per la stampa dei settaggi */
  short int size, dir;   /* dimensione e direzione della stringa */
  char set;		 /* variabile di input */
  short int n;           /* indice della font */
  short int hj, vj;      /* allineamento orizzontale e verticale */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);    /* stampa messaggi */
  outtextxy(10, 1, "SCRIVI TESTO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Batti il testo che vuoi scrivere e premi <Invio>");
  for(i=2; i<=60; i++)  { gotoxy(i, 4); printf(" "); }  /* rettangolo dell'input */
  rectangle(7, 47, 480, 64);
  gotoxy(2, 4);
  ctrl = getstring(string, 58);   /* input stringa di massimo 58 caratteri */

  setfillstyle(1, 8);     /* cancella messaggi */
  bar(0, 0, 500, 100);

  if(ctrl == 0)           /* eventuale uscita */
     return;

  outtextxy(5, 80, "Usa le freccie per scegliere la Font e la dimensione");
  outtextxy(5, 90, "e premi <Invio> quando hai finito o Esc per smettere");
  n = 0;        /* inizializzazione e visualizzazione sullo schermo delle variabili per la font e la dimensione */
  size = 4;
  sprintf(sprn, "Font:%s   Dimensione:%d", fontname[n], size);
  outtextxy(5, 105, sprn);
  outtextxy(5, 5, string);
  while(set != ESC && set != 13)   /* scelta Font e dimensionoe */
   {
    set = getch();
    bar(0, 0, 500, 75);       /* cancella scritte precedenti */
    bar(3, 102, 250, 118);
    if(set == 0)
     {
      set = getch();
      if(set == LEFT)		   /* freccia a sinistra */
       {
	n --;
	if(n < 0) n ++;
       }
      if(set == RIGHT)		   /* freccia a destra */
       {
	n ++;
	if(n > 12) n --;
       }
      if(set == DOWN)		   /* freccia in giu */
       {
	size --;
	if(size < 0) size ++;
       }
      if(set == UP)		   /* freccia in su  */
       {
	size ++;
	if(size > 10) size --;
       }
     }
    setviewport(0, 0, 500, 75, 1);    /* finestra grafica per la visualizzazione del testo */
    if(n == 0)          /* se n Š uguale a 0 stampa la stringa con la font di default altrimenti con la font scelta */
      settextstyle(DEFAULT_FONT, 0, 0);
    else
      settextstyle(installuserfont(filename[n]), 0, size);
    outtextxy(5, 5, string);
    setviewport(0, 0, 639, 479, 1);    /* cancella finestra grafica per la visualizzazione sul video della font e della dimensione */
    settextstyle(DEFAULT_FONT, 0, 0);
    sprintf(sprn, "Font:%s   Dimensione:%d", fontname[n], size);
    outtextxy(5, 105, sprn);
   }
  bar(0, 0, 500, 118);     /* cancella messaggi */

  settextstyle(DEFAULT_FONT, 0, 0);
  if(set == ESC)
    return;

  set = 200;	/* modifica il valore di set per eseguire il successivo ciclo while */

  hj = 0;      /* inizializzazione variabili */
  vj = 2;
  outtextxy(5, 80, "Usa le freccie per scegliere l'allineamento del testo");
  outtextxy(5, 90, "dal punto e premi <Invio> o premi ESC per smettere");
  line(256, 60, 264, 60);   /* croce */
  line(260, 56, 260, 64);
  sprintf(sprn, "%s %s", hjust[hj], vjust[vj]);
  outtextxy(260, 60, sprn);    /* visualizzazione allineamento iniziale */
  while(set != 13 && set != ESC)    /* scelta allineamento testo */
   {
    set = getch();
    bar(0, 0, 500, 75);     /* cancella messaggi precedenti */
    if(set == 0)
     {
      set = getch();
      if(set == LEFT)           /* freccia a sinistra */
       {
	hj ++;
	if(hj == 3) hj --;
       }
      if(set == RIGHT)		/* freccia a destra */
       {
	hj --;
	if(hj == -1) hj ++;
       }
      if(set == DOWN)           /* freccia in giu */
       {
	vj ++;
	if(vj == 3) vj --;
       }
      if(set == UP)             /* freccia in su */
       {
	vj --;
	if(vj == -1) vj ++;
       }
     }
    settextjustify(hj, vj);    /* visualizzazione dell'allineamento del testo */
    line(256, 60, 264, 60);
    line(260, 56, 260, 64);
    sprintf(sprn, "%s %s", hjust[hj], vjust[vj]);
    outtextxy(260, 60, sprn);
   }
  bar(0, 0, 500, 118);    /* cancella messaggi */

  if(set == ESC)             /* eventuale uscita */
   {
    settextstyle(DEFAULT_FONT, 0, 0);      /* ripristino settaggi originali */
    settextjustify(LEFT_TEXT, TOP_TEXT);
    return;
   }

  set = 200;        /* modifica il valore di set per l'esecuzione del prossimo ciclo while */

  dir = 0;           /* inizializzazione variabile */
  settextjustify(LEFT_TEXT, TOP_TEXT);
  outtextxy(5, 80, "Usa i tasti sinistra e destra per scegliere la direzione");
  outtextxy(5, 90, "del testo e premi <Invio> o ESC per smettere");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(20, 20, "Orizzontale");   /* visualizza la direzione iniziale */
  while(set != 13 && set != ESC)    /* scelta direzione */
   {
    set = getch();
    bar(0, 0, 500, 75);
    if(set == 0)
     {
      set = getch();
      if(set == LEFT)           /* freccia a sinistra */
       {
	dir --;
	if(dir == -1) dir ++;
       }
      if(set == RIGHT)		/* freccia a destra */
       {
	dir ++;
	if(dir == 2) dir --;
       }
     }
    if(dir == 0)       /* se dir Š uguale a 0 viene scelto la direzione orizzontale */
     {
      settextstyle(DEFAULT_FONT, dir, 0);
      outtextxy(20, 20, "Orizzontale");
     }
    if(dir == 1)       /* se dir Š uguale a 0 viene scelto la direzione verticale */
     {
      settextstyle(DEFAULT_FONT, dir, 0);
      outtextxy(60, 1, "Verticale");
     }
   }
  bar(0, 0, 500, 118);   /* cancella messaggi precedenti */

  if(set == ESC)     /* eventuale uscita */
   {
    settextstyle(DEFAULT_FONT, 0, 0);       /* ripristina i settaggi originali */
    settextjustify(LEFT_TEXT, TOP_TEXT);
    return;
   }

  setcolor(setcol);         /* settaggi scelti */
    if(n == 0)
      settextstyle(DEFAULT_FONT, dir, 0);
    else
      settextstyle(installuserfont(filename[n]), dir, size);
  settextjustify(hj, vj);
  setviewport(160, 120, 480, 360, 1);   /* finestra grafica */
  outtextxy(x-160, y-120, string);      /* stampa definitiva del testo */
  setviewport(0, 0, 639, 479, 1);       /* cancella finesta grafica */
  settextstyle(DEFAULT_FONT, 0, 0);     /* ripristino settaggi originali */
  settextjustify(LEFT_TEXT, TOP_TEXT);
 }   /* fine text */

/* Seleziona un'area da copiare, tagliare o cancellare. Per la traccia del rettangolo */
/* che indica l'area da selezionare vengono utilizzate le stesse procedure di dline() */
/* o di rect(), con la differenza che viene modificato lo stile delle linee. Dopo     */
/* aver selezionato l'area viene chiesto se copiarla, tagliarla o cancellarla.	      */
void select()
 {
  int x2, y2;       /* coordinate secondo punto */
  char ch;          /* variabile di input */

  setcolor(15);           /* stampa messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SELEZIONA");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per selezionare un area premi <Invio>");
  outtextxy(10, 40, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per smettere");

  setcolor(setcol);

  x2 = x;       /* inizialmente pone le coordinate del secondo punto uguali a quelle del cursore */
  y2 = y;

  setcolor(15);                       /* quadrati posizione cursore */
  setfillstyle(1, 13);
  bar3d(503, 89, 624, 116, 0, 0);
  setfillstyle(1, bkcol);
  bar3d(507, 93, 620, 112, 0, 0);
  gotoxy(65, 7);
  printf("x=%d ; y=%d", x2, y2);

  setwritemode(XOR_PUT);      /* setta la modalit… di scrittura delle linee in XOR */
  setcolor(setcol);
  setlinestyle(DOTTED_LINE, 0, 1);   /* modifica lo stile delle linee */
  setcolor(curcol);
  rectangle(x, y, x2, y2);    /* scrive primo rettangolo */
  while(ch != 13 && ch != ESC && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      rectangle(x, y, x2, y2); /* cancella il rettangolo precedente */
      x2 = mouse.xPos();       /* viene assegnato al secondo punto la posizione del mouse */
      y2 = mouse.yPos();
      rectangle(x, y, x2, y2); /* disegna il rettangolo nella nuova posizione */
     }

    ch = -1;	      /* pone ch = -1 per evitare errori */
    if(kbhit())      /* se viene premuto un tasto dalla tastiera */
      ch = getch();
    if(ch == 0)      /* se viene premuto un tasto speciale (come i tasti cursore) */
     {
      ch = getch();  /* doppia lettura del tasto per evitare che altri tasti eseguono una stessa operazione */
      rectangle(x, y, x2, y2); /* cancella il rettangolo precedente */
      setcolor(curcol);
      movecur(&x2, &y2, ch);   /* sposta x2 e y2 secondo ch */
      rectangle(x, y, x2, y2); /* traccia il rettangolo nella nuova posizione */
      mouse.Move(x2, y2);      /* muove anche il cursore del mouse nella posizione del secondo punto */
     }

    gotoxy(65, 7);		          /* stampa coordinate x2, y2 */
    printf("x=%d ; y=%d", x2, y2);
   }
  if(ch == -1)    /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON);  /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }

  setfillstyle(1, 8);      /* cancella messaggi */
  bar(0, 0, 450, 100);
  bar(503, 89, 624, 116);

  if(ch == ESC)         /* eventuale uscita */
   {
    setwritemode(XOR_PUT);
    rectangle(x, y, x2, y2);  /* cancella il rettangolo precedente */
    setwritemode(COPY_PUT);   /* ripristina la modalit… di scrittura normale */
    putpixel(x, y, curcol);   /* legge il colore del pixel occupato dal cursore */
    setlinestyle(SOLID_LINE, 0, 1);  /* ripristina lo stile delle linee originali */
    mouse.Move(x, y);         /* visualizza il cursore */
    return;                   /* sposta il mouse nella posizione del cursore */
   }

  outtextxy(5, 5, "Scegli un opzione:");            /* stampa messaggi */
  outtextxy(5, 15, "1. Copia area selezionata");
  outtextxy(5, 25, "2. Taglia area selezionata");
  outtextxy(5, 35, "CANC. Cancella area selezionata");
  outtextxy(5, 45, "ESC. Esci dalla modalit…");
  ch = getch();                     /* scelta opzione */
  bar(0, 0, 450, 100);
  setcolor(curcol);
  rectangle(x, y, x2, y2);      /* cancella rettangolo */
  setlinestyle(SOLID_LINE, 0, 1);   /* ripristina lo stile delle linee originale */
  if(ch == '1') copy(x2, y2);   /* copia l'area selezionata */
  if(ch == '2') cut(x2, y2);    /* cancella e copia l'area selezionata */
  if(ch == 0)
   {
    ch = getch();
    if(ch == 83)       /* tasto CANC */
      cancel(x2, y2);    /* cancella l'area selezionata */
   }

  setwritemode(COPY_PUT);   /* ripristina i settaggi iniziali */
  putpixel(x, y, oldc);
  x = x2;
  y = y2;
  mouse.Move(x, y);
  oldc = getpixel(x, y);   /* memorizza il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol);  /* visualizza cursore */
  setcolor(setcol);
 }    /* fine select */

/* Copia l'area del rettangolo di coordinate x, y ed x2, y2. Dopo aver memorizzato le       */
/* dimensioni x ed y (per tracciare il rettangolo intorno all'area quando la incolliamo),   */
/* viene memorizzata l'area dopo averne allocato a picture la dimensione (in byte)          */
void copy(int x2, int y2)
 {
  xp = x - x2;                 /* memorizza la dimensione x dell'area (in pixel) */
  if(xp < 0)  xp = xp * (-1);  /* se il risultato dell'operazione precedente Š negativo, viene trasformato in positivo */
  yp = y - y2;                 /* stesse operazioni per la dimensione y */
  if(yp < 0)  yp = yp * (-1);

  free(picture);                   /* libera la memoria occupata da un immagine precedente */
  putpixel(x, y, oldc);            /* nasconde cursore */
  dim = imagesize(x, y, x2, y2);   /* calcola la dimensione (in byte) dell'intera area */
  picture = malloc(dim);           /* allocazione di un blocco di memoria dalle dimensioni di dim */
  getimage(x, y, x2, y2, picture); /* copia area selezionata */
 }  /* fine copy */

/* Copia e dopo cancella l'area del rettangolo di coordinate x, y ed x2, y2. Per copiare  */
/* l'area vengono eseguite le stesse procedure di copy(int, int), quindi viene cancellata */
/* scrivendo l'area selezionata in modalita XOR.					  */
void cut(int x2, int y2)
 {
  xp = x - x2;                 /* memorizza la dimensione x dell'area (in pixel) */
  if(xp < 0)  xp = xp * (-1);  /* se il risultato dell'operazione precedente Š negativo, viene trasformato in positivo */
  yp = y - y2;                 /* stesse operazioni per la dimensione y */
  if(yp < 0)  yp = yp * (-1);

  free(picture);                   /* libera la memoria occupata da un immagine precedente */
  putpixel(x, y, oldc);            /* nasconde cursore */
  dim = imagesize(x, y, x2, y2);   /* calcola la dimensione (in byte) dell'intera area */
  picture = malloc(dim);           /* allocazione di un blocco di memoria dalle dimensioni di dim */
  getimage(x, y, x2, y2, picture); /* copia area selezionata */
  if(x < x2 && y < y2)  putimage(x, y, picture, XOR_PUT);   /* cancella l'area secondo i valori di x, y, x2 e y2 */
  if(x > x2 && y < y2)  putimage(x2, y, picture, XOR_PUT);
  if(x > x2 && y > y2)  putimage(x2, y2, picture, XOR_PUT);
  if(x < x2 && y > y2)  putimage(x, y2, picture, XOR_PUT);
 }   /* fine cut */

/* Cancella il rettangolo di coordinate x, y ed x2, y2 */
void cancel(int x2, int y2)
 {
  setfillstyle(1, 0);
  bar(x, y, x2, y2);       /* eliminazione area selezionata */
 }   /* fine cancel */

/* Incolla l'area che Š stata copiata. Per spostare l'area viene scritta in modalit… */
/* XOR, per stamparla definitamente viene copiata direttamente (modalit… COPY).      */
void paste()
 {
  int x2, y2;       /* coordinate punto iniziale dell'area memorizzata */
  char ch;          /* variabile di input */

  setcolor(15);                         /* visualizza messaggi */
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "INCOLLA IMMAGINE");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per spostare l'area e premi <Invio>");
  outtextxy(10, 40, "Oppure utilizza il mouse e premi il tasto sinistro");
  outtextxy(10, 65, "Premi ESC per smettere");

  x2 = x;                          /* assegna ad x2 e y2 le coordinate del cursore, */
  if(x2+xp > 480) x2 = 480 - xp;   /* se la dimensione x o y supera la lavagna,     */
  y2 = y;                          /* vengono assegnati a x2 o y2 i valori minimi   */
  if(y2+yp > 360) y2 = 360 - yp;

  putpixel(x, y, oldc);           /* nasconde cursore */

  setcolor(15);                       /* quadrati posizione cursore */
  setfillstyle(1, 13);
  bar3d(503, 89, 624, 116, 0, 0);
  setfillstyle(1, bkcol);
  bar3d(507, 93, 620, 112, 0, 0);
  gotoxy(65, 7);
  printf("x=%d ; y=%d", x2, y2);

  setwritemode(XOR_PUT);  /* setta la modalit… di scrittura delle linee in XOR */
  setlinestyle(DOTTED_LINE, 0, 1);    /* modifica lo stile delle linee */
  rectangle(x2, y2, x2+xp, y2+yp);    /* traccia un rettangolo intorno all'area */
  putimage(x2, y2, picture, XOR_PUT); /* scrive l'area nella posizione iniziale (in modalita XOR) */
  mouse.xLimit(160, 480-xp);          /* modifica i limiti del mouse */
  mouse.yLimit(120, 360-yp);
  while(ch != 13 && ch != ESC && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      rectangle(x2, y2, x2+xp, y2+yp);     /* cancella il rettangolo precedente */
      putimage(x2, y2, picture, XOR_PUT);  /* cancella l'area nella posizione precedente */
      x2 = mouse.xPos();    /* sposta l'area nella posizione del mouse */
      y2 = mouse.yPos();
      rectangle(x2, y2, x2+xp, y2+yp);     /* scrive il rettangolo */
      putimage(x2, y2, picture, XOR_PUT);  /* scrive l'area nella nuova posizione */
     }

    ch = -1;
    if(kbhit())             /* se viene premuto un tasto */
      ch = getch();
    if(ch == 0)
     {
      ch = getch();
      rectangle(x2, y2, x2+xp, y2+yp);      /* cancella rettangolo precedente */
      putimage(x2, y2, picture, XOR_PUT);   /* cancella l'area nella posizione precedente */
      if(ch == DOWN)  { y2 ++;  if(y2+yp == 361) y2 --; }  /* freccia in giu */
      if(ch == RIGHT)  { x2 ++;  if(x2+xp == 481) x2 --; } /* freccia a destra */
      if(ch == UP)  { y2 --;  if(y2 == 119) y2 = 120; }    /* freccia in su */
      if(ch == LEFT)  { x2 --;  if(x2 == 159) x2 = 160; }  /* freccia a sinistra */
      if(ch == HOME)             /* tasto Home */
       {
	x2 --;  y2 --;
	if(x2 == 159) x2 = 160;
	if(y2 == 119) y2 = 120;
       }
      if(ch == PAGUP)             /* tasto PagUp */
       {
	x2 ++;  y2 --;
	if(x2+xp == 481) x2 --;
	if(y2 == 119) y2 = 120;
       }
      if(ch == PAGDN)             /* tasto PagDown */
       {
	x2 ++;  y2 ++;
	if(x2+xp == 481) x2  --;
	if(y2+xp == 361) y2  --;
       }
      if(ch == END)             /* tasto End */
       {
	x2 --;  y2 ++;
	if(x2 == 159) x2 = 160;
	if(y2+yp == 361) y2 --;
       }
      rectangle(x2, y2, x2+xp, y2+yp);     /* scrive il rettangolo */
      putimage(x2, y2, picture, XOR_PUT);  /* scrive l'area nella nuova posizione */
     }

    gotoxy(65, 7);		          /* stampa coordinate x2, y2 */
    printf("x=%d ; y=%d", x2, y2);
   }
  if(ch == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON); /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.xLimit(160, 480);    /* ripristina i limiti del mouse precedenti */
  mouse.yLimit(120, 360);

  setfillstyle(1, 8);        /* cancella messaggi */
  bar(0, 0, 450, 100);
  bar(503, 89, 624, 116);
  setcolor(15);

  rectangle(x2, y2, x2+xp, y2+yp);    /* cancella il rettangolo precedente */
  setwritemode(COPY_PUT);             /* ripristina la modalit… di scrittura */
  setlinestyle(SOLID_LINE, 0, 1);     /* ripristina lo stile delle linee */

  if(ch == ESC)     /* eventuale uscita */
   {
    putimage(x2, y2, picture, XOR_PUT); /* cancella l'immagine dell'area */
    setcolor(setcol);
    mouse.Move(x, y);
    return;
   }

  putimage(x2, y2, picture, COPY_PUT);   /* stampa definitiva dell'immagine */

  putpixel(x, y, oldc);      /* cancella cursore */
  x = x2;                    /* sposta il cursore nella posizione di x2 e y2 */
  y = y2;
  mouse.Move(x, y);          /* sposta il mouse */
  oldc = getpixel(x, y);     /* memorizza il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol);    /* visualizza cursore */
  setcolor(setcol);
 }    /* fine paste */

/* Sposta il cursore in una nuova posizione. La funzione chiede valori finchŠ non sono     */
/* compresi tra quelli richiesti o finchŠ non viene premuto ESC per ritornare al programma */
void move()
 {
  short int xm, ym;     /* coordinate x ed y */
  int ctrl;             /* controllo input */

  setcolor(setcol);

  for(i=2; i<=60; i++)  { gotoxy(i, 2); printf(" "); }   /* rettangolo */
  for(i=2; i<=60; i++)  { gotoxy(i, 3); printf(" "); }
  for(i=2; i<=60; i++)  { gotoxy(i, 4); printf(" "); }
  rectangle(7, 15, 480, 64);
  gotoxy(2, 2);
  printf("POSIZIONA CURSORE (valori compresi tra 160/480 e 120/360)\n");
  while(xm < 160 || xm > 480)  /* chiede un valore finche non Š compreso tra 160 e 480 */
   {
    gotoxy(10, 3);
    printf("     ");
    gotoxy(2, 3);
    printf("Dammi x:");
    ctrl = getstring(buffer, 3);  /* input di una stringa di massimo 3 caratteri */

    if(ctrl == 0)       /* eventuale uscita */
     {
      setfillstyle(1, 8);
      bar(0, 0, 500, 100);   /* cancella stringhe */
      return;
     }

    xm = atoi (buffer);
   }
  while(ym < 120 || ym > 360)  /* chiede un valore finche non Š compreso tra 120 e 360 */
   {
    gotoxy(10, 4);
    printf("     ");
    gotoxy(2, 4);
    printf("Dammi y:");
    ctrl = getstring(buffer, 3);   /* input di una stringa di massimo 3 caratteri */

    if(ctrl == 0)       /* eventuale uscita */
     {
      setfillstyle(1, 8);
      bar(0, 0, 500, 100);  /* cancella scritte */
      return;
     }

    ym = atoi (buffer);
   }
  putpixel(x, y, oldc);   /* cancella cursore */
  x = xm;                 /* modifica coordinate cursore */
  y = ym;
  mouse.Move(x, y);       /* sposta cursore del mouse */
  oldc = getpixel(x, y);  /* memorizza il colore del pixel occupato dal cursore */
  putpixel(x, y, curcol); /* visualizza cursore */
  setfillstyle(1, 8);     /* cancella messaggi */
  bar(0, 0, 500, 100);
 }  /* fine move */

/* Modifica i valori di x2 ed y2 secondo il valore di ch. Viene utilizzata da molte funzioni    */
/* per tracciare le forme geometriche, le variabili x2 ed y2 sono dei puntatori in modo che     */
/* vengono modificate le variabili della funzione che la chiama (e che quindi non dovr… mandare */
/* il valore delle variabili, ma l'indirizzo delle variabili aggiungendo l'operatore &).        */
/* N.B. I puntatori non possono utilizzare gli operatori di aumento e decremento ++ e -- .      */
void movecur(int *x2, int *y2, char ch)
 {
  if(ch == DOWN)  { *y2 = *y2 + 1;  if(*y2 == 361) *y2 = 360; }
  if(ch == UP)  { *y2 = *y2 - 1;  if(*y2 == 119) *y2 = 120; }
  if(ch == RIGHT)  { *x2 = *x2 + 1;  if(*x2 == 481) *x2 = 480; }
  if(ch == LEFT)  { *x2 = *x2 - 1;  if(*x2 == 159) *x2 = 160; }
  if(ch == HOME)             /* tasto Home */
   {
    *x2 = *x2 - 1;  *y2 = *y2 - 1;
    if(*x2 == 159) *x2 = 160;
    if(*y2 == 119) *y2 = 120;
   }
  if(ch == PAGUP)             /* tasto PagUp */
   {
    *x2 = *x2 + 1;  *y2 = *y2 - 1;
    if(*x2 == 481) *x2 = 480;
    if(*y2 == 119) *y2 = 120;
   }
  if(ch == PAGDN)             /* tasto PagDown */
   {
    *x2 = *x2 + 1;  *y2 = *y2 + 1;
    if(*x2 == 481) *x2 = 480;
    if(*y2 == 361) *y2 = 360;
   }
  if(ch == END)             /* tasto End */
   {
    *x2 = *x2 - 1;  *y2 = *y2 + 1;
    if(*x2 == 159) *x2 = 160;
    if(*y2 == 361) *y2 = 360;
   }
 }    /* fine movecur */

/* Sceglie il colore. La variabile cont viene utilizzata per spostare il cursore del colore  */
/* e per indicarne il valore, questa Š un puntatore in modo che modifichi la variabile della */
/* funzione che ha chiamato questa funzione.                                                 */
/* Durante la scelta del colore vengono cambiati i colori del set degli stili.               */
/* La funzione ritorna 0 se viene premuto il tasto ESC altrimenti ritorna il valore 1.       */
int choosecol(int *cont)
 {
  char nc[5];             /* stringa per stampa del numero del colore */
  char ch;		  /* variabile di input */

  mouse.xLimit(1, 638);   /* modifica dei limiti del mouse nei rettangoli dei colori */
  mouse.yLimit(451, 478);
  mouse.Move(340, 465);   /* sposta il mouse nel colore centrale */
  mouse.Show();           /* visualizza il cursore del mouse */

  *cont = 8;            /* inizializzazione variabile */
  setcolor(13);
  sprintf(nc, "%d ", *cont);
  outtextxy((*cont*40)+15, 440, nc); /* visualizza cursore indicante il colore (cambiando il colore del numero sopra il rettangolo) */
  setcolor(15);
  for(i=0; i<12; i++)      /* visualizza il set degli stili con il colore di cont */
   {
    setfillstyle(i, *cont);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  while(ch != ESC && ch != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 440, nc); /* cancella il cursore del colore scrivendolo il numero del colore di nuovo bianco */
      *cont = -1;
      for(i=1; i<mouse.xPos(); i=i+40)   /* per individuare il colore scelto utilizzando il mouse */
	*cont = *cont + 1;
     }

    ch = -1;
    if(kbhit())             /* se viene premuto un tasto */
      ch = getch();
    if(ch == 0)
     {
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 440, nc); /* cancella il cursore del colore scrivendolo il numero del colore di nuovo bianco */
      ch = getch();
      if(ch == RIGHT)                   /* freccia a destra */
       {
	*cont = *cont + 1;
	if(*cont == 16) *cont = 0;
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	*cont = *cont - 1;
	if(*cont < 0) *cont = 15;
       }
     }
    setcolor(15);
    for(i=0; i<12; i++)   /* visualizza il set degli stili con il colore di cont */
     {
      setfillstyle(i, *cont);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setcolor(*cont);      /* setta il colore con il valore di cont */
    if(*cont == 8) setcolor(13);  /* altrimenti non si vedrebbe il cursore */
    if(*cont == 15) setcolor(7);
    sprintf(nc, "%d ", *cont);
    outtextxy((*cont*40)+15, 440, nc);  /* visualizza il cursore del colore */
   }
  setcolor(15);
  for(i=0; i<16; i++)        /* cancella cursore del colore */
   {
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }

  if(ch == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON); /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Pressed(LEFTBUTTON);
  mouse.Hide();               /* nasconde il cursore del mouse */
  mouse.xLimit(160, 480);     /* setta i limiti del mouse precedenti */
  mouse.yLimit(120, 360);
  mouse.Move(x, y);           /* sposta il mouse nella posizione del cursore */

  if(ch == ESC) return 0;
  return 1;
 }   /* fine choosecol */

/* Sceglie lo stile del riempiento di un'area chiusa. Ha le stesse caratteristiche di */
/* choosecol, le differenze sono le differenti coordinate dei numeri che indicano il  */
/* cursore e il massimo valore di cont che Š 11 				      */
int choosestyle(int *cont)
 {
  char nc[5];             /* stringa per stampa del numero del colore */
  char ch;		  /* variabile di input */

  mouse.xLimit(1, 478);   /* modifica dei limiti del mouse nei rettangoli degli stili */
  mouse.yLimit(406, 433);
  mouse.Move(60, 420);    /* sposta il mouse sul primo set */
  mouse.Show();           /* visualizza il cursore del mouse */

  *cont = 1;           /* inizializzazione variabile */
  setcolor(13);
  sprintf(nc, "%d ", *cont);
  outtextxy((*cont*40)+15, 395, nc); /* visualizza cursore indicante lo stile (cambiando il colore del numero sopra il rettangolo) */
  while(ch != ESC && ch != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 395, nc); /* cancella il cursore dello stile scrivendo il numero dello stile di nuovo bianco */
      *cont = -1;
      for(i=1; i<mouse.xPos(); i=i+40)  /* per individuare lo stile scelto utilizzando il mouse */
	*cont = *cont + 1;
     }

    ch = -1;
    if(kbhit())			/* se viene premuto un tasto */
      ch = getch();
    if(ch == 0)
     {
      ch = getch();
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 395, nc); /* cancella il cursore dello stile scrivendo il numero dello stile di nuovo bianco */
      if(ch == RIGHT)                   /* freccia a destra */
       {
	*cont = *cont + 1;
	if(*cont == 12) *cont = 0;
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	*cont = *cont - 1;
	if(*cont < 0) *cont = 11;
       }
     }
    setcolor(13);
    sprintf(nc, "%d ", *cont);
    outtextxy((*cont*40)+15, 395, nc); /* visualizza il cursore dello stile */
   }
  setcolor(15);
  outtextxy((*cont*40)+15, 395, nc);  /* cancella cursore dello stile */

  if(ch == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON); /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Pressed(LEFTBUTTON);
  mouse.Hide();               /* nasconde il cursore del mouse */
  mouse.xLimit(160, 480);     /* setta i limiti del mouse precedenti */
  mouse.yLimit(120, 360);
  mouse.Move(x, y);           /* sposta il mouse nella posizione del cursore */

  if(ch == ESC) return 0;
  return 1;
 }   /* fine choosestyle */

/* Sceglie il colore del bordo dell'area da colorare o il colore del background.   */
/* Ha le stesse caratteristiche di choosecol, tranne durante la scelta del colore  */
/* perchŠ non vengono cambiati i colori del set degli stili.			   */
int choosecolborde(int *cont)
 {
  char nc[5];             /* stringa per stampa del numero del colore */
  char ch;		  /* variabile di input */

  mouse.xLimit(1, 638);   /* modifica dei limiti del mouse nei rettangoli dei colori */
  mouse.yLimit(451, 478);
  mouse.Move(340, 465);   /* sposta il mouse nel colore centrale */
  mouse.Show();           /* visualizza il cursore del mouse */

  *cont = 8;            /* inizializzazione variabile */
  setcolor(13);
  sprintf(nc, "%d ", *cont);
  outtextxy((*cont*40)+15, 440, nc); /* visualizza cursore indicante il colore (cambiando il colore del numero sopra il rettangolo) */
  while(ch != ESC && ch != 13 && !mouse.LB_Dn()) /* finchŠ non viene premuto INVIO, ESC, o tasto sinistro del mouse */
   {
    mouse.Position();  /* legge la posizione del mouse */
    mouse.Motion();    /* legge contatori della distanza dall'ultima chiamata alla funzione */
    if(mouse.xCount() || mouse.yCount()) /* se viene mosso il mouse */
     {
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 440, nc); /* cancella il cursore del colore scrivendolo il numero del colore di nuovo bianco */
      *cont = -1;
      for(i=1; i<mouse.xPos(); i=i+40)   /* per individuare il colore scelto utilizzando il mouse */
	*cont = *cont + 1;
     }

    ch = -1;
    if(kbhit())             /* se viene premuto un tasto */
      ch = getch();
    if(ch == 0)
     {
      setcolor(15);
      sprintf(nc, "%d ", *cont);
      outtextxy((*cont*40)+15, 440, nc); /* cancella il cursore del colore scrivendolo il numero del colore di nuovo bianco */
      ch = getch();
      if(ch == RIGHT)                   /* freccia a destra */
       {
	*cont = *cont + 1;
	if(*cont == 16) *cont = 0;
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	*cont = *cont - 1;
	if(*cont < 0) *cont = 15;
       }
     }
    setcolor(*cont);      /* setta il colore con il valore di cont */
    if(*cont == 8) setcolor(13);  /* altrimenti non si vedrebbe il cursore */
    if(*cont == 15) setcolor(7);
    sprintf(nc, "%d ", *cont);
    outtextxy((*cont*40)+15, 440, nc);  /* visualizza il cursore del colore */
   }
  setcolor(15);
  for(i=0; i<16; i++)             /* cancella cursore del colore */
   {
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }

  if(ch == -1)   /* se Š stato premuto il tasto sinistro del mouse */
   {
    mouse.Released(LEFTBUTTON); /* legge lo stato del tasto sinistro */
    if(mouse.Exists())
      while(!mouse.Released(LEFTBUTTON)); /* attende finchŠ Š premuto il tasto sinistro (per evitare errori) */
   }
  mouse.Pressed(LEFTBUTTON);
  mouse.Hide();               /* nasconde il cursore del mouse */
  mouse.xLimit(160, 480);     /* setta i limiti del mouse precedenti */
  mouse.yLimit(120, 360);
  mouse.Move(x, y);           /* sposta il mouse nella posizione del cursore */

  if(ch == ESC) return 0;
  return 1;
}   /* fine choosecolborde */

/* Legge una stringa di caratteri limitati da max */
int getstring(char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int curx, cury;   /* posizione iniziale cursore */

  curx = wherex();   /* memorizzazione delle coordinate x, y iniziali del */
  cury = wherey();   /* cursore e azzeramento variabile nc                */
  nc = 0;

  while(ch != 27 && ch != 13)
   {
    gotoxy(curx+nc, cury);
    ch = getch();
    if(nc == max)        /* se il cursore supera max stampa un blank */
      printf(" ");       /* altrimenti stampa il carattere           */
    else
     {
      if(ch > 31)          /* se Š battuto un carattere lo memorizza nella  */
       {                   /* stringa e incrementa la posizione del cursore */
	printf("%c", ch);
	string[nc] = ch;
	nc ++;
	if(nc > max)
	  nc --;
       }
     }

    if(ch == 8)  /* se viene premuto BACK-SPACE la posizione del cursore Š  */
     {           /* decrementata e viene cancellato il carattere precedente */
      nc --;
      if(nc < 0)
	nc ++;
      gotoxy(curx+nc, cury);
      printf("  ");
     }

    if(ch == 27)         /* se viene premuto ESC restituisce 0 */
     {
      printf("\n");
      string[nc] = '\0';
      return 0;
     }
   }
      printf("\n");      /* se viene premuto INVIO viene aggiunto uno \0 */
      string[nc] = '\0'; /* per indicare la fine della stringa e         */
      return 1;          /* restituisce 1				 */
 } /* fine getstring */

/* Chiede la conferma di uscita. Se viene accettata ritorna 1 altrimenti ritorna 0 */
int end()
 {
  char conf;		/* conferma uscita */

  setcolor(15);
  outtextxy(5, 5, "Vuoi uscire ?");    /* tasto ESC */
  outtextxy(5, 15, "Premi ESC per uscire o un altro tasto per continuare");
  conf = getch();
  if(conf != ESC)
   {
    setfillstyle(1, 8);
    bar(0, 0, 500, 50);  /* cancella messaggi */
    setcolor(setcol);
    return 0;
   }
  return 1;
 }    /* fine end() */

/* Presentazione del programma. Vengono spostate e zoomate varie scritte o lettere per */
/* lo schermo.									       */
void introduction()
 {
  void *text;		/* memorizza immagine testo per lo scrolling */

  settextstyle(installuserfont("tscr.chr"), 0, 4);
  outtextxy(4, 200, "Turbo");
  text = malloc(imagesize(0, 200, 110, 245));
  getimage(0, 200, 110, 245, text);
  for(i=0; i<150; i++)
   {
    putimage(i, 200, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(5);
  settextstyle(installuserfont("sans.chr"), 0, 4);
  outtextxy(615, 200, "P");
  text = malloc(imagesize(610, 209, 639, 235));
  getimage(610, 209, 639, 235, text);
  for(i=610; i>280; i--)
   {
    putimage(i, 209, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(4);
  outtextxy(615, 200, "a");
  text = malloc(imagesize(610, 212, 635, 238));
  getimage(610, 212, 635, 238, text);
  for(i=610; i>300; i--)
   {
    putimage(i, 212, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(3);
  outtextxy(615, 199, "i");
  text = malloc(imagesize(612, 202, 620, 240));
  getimage(612, 202, 620, 240, text);
  for(i=612; i>322; i--)
   {
    putimage(i, 202, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(2);
  outtextxy(615, 199, "n");
  text = malloc(imagesize(612, 205, 630, 242));
  getimage(612, 205, 630, 242, text);
  for(i=612; i>332; i--)
   {
    putimage(i, 205, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(1);
  outtextxy(615, 199, "t");
  text = malloc(imagesize(612, 209, 630, 237));
  getimage(612, 209, 630, 237, text);
  for(i=612; i>351; i--)
   {
    putimage(i, 209, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  settextstyle(installuserfont("trip.chr"), 0, 4);
  setcolor(14);
  outtextxy(382, 1, "C++");
  text = malloc(imagesize(381, 1, 440, 41));
  getimage(381, 1, 440, 41, text);
  for(i=1; i<200; i++)
   {
    putimage(381, i, text, COPY_PUT);
    delay(1);
   }
  if(kbhit())
   {
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(7);
  settextstyle(installuserfont("trip.chr"), 0, 5);
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  outtextxy(315, 255, "2.1");

  setcolor(15);                /* ingrandimento scritta */
  settextstyle(TRIPLEX_FONT, HORIZ_DIR, 1);
  outtextxy(300, 350, "by Diego Pettisani");
  for(i=1; i<=7; i++)
   {
    setcolor(0);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i);
    outtextxy(300, 350, "by Diego Pettisani");
    setcolor(15);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i+1);
    outtextxy(300, 350, "by Diego Pettisani");
    delay(50);
   }

  for(i=8; i>=5; i--)        /* rimpicciolimento scritta */
   {
    setcolor(0);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i);
    outtextxy(300, 350, "by Diego Pettisani");
    setcolor(15);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i-1);
    outtextxy(300, 350, "by Diego Pettisani");
    delay(50);
   }

  free(text);        /* liberia la memoria allocata di text */
  settextjustify(LEFT_TEXT, TOP_TEXT);
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(480, 460, "Copyright (c) 1995");
 }  /* fine introduction */