#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>
#include <string.h>

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define HOME 71
#define PAGUP 73
#define PAGDN 81
#define END 79
#define ESC 27

void presentazione();        /* presentazione programma */
void campo();                /* preparazione schermo */
void repaint();              /* reset schermo e variabili */
void help();	             /* help su tasti funzione */
void load();                 /* apri disegno */
void save();                 /* salva disegno */
void savenow();              /* salvataggio veloce disegno */
void colorpen();             /* cambia colore pennello */
void background();           /* cambia colore sfondo */
void paint();                /* dipingi spazio */
void lin();                  /* disegna linea */
void rect();                 /* disegna rettangolo */
void colorect();             /* disegna rettangolo colorato */
void circ();                 /* disegna cerchio */
void ellisse();              /* disegna archi ed ellissi */
void colorcirc();            /* disegna cerchi ed ellissi colorati */
void text();	             /* scrivi testo */
void select();	             /* seleziona un area */
void copy();	             /* copia area selezionata*/
void cut();	             /* taglia area */
void cancel();	             /* cancella area selezionata */
void paste();	             /* incolla area copiata */
void move();                 /* sposta cursore */
void choosecol();            /* funzione per la scelta dei colori */
void choosestyle();          /* funzione per la scelta dello stile */
void choosecolborde();       /* funzione per la scelta del colore del bordo */
void movecur();              /* funzione per lo spostamento di un cursore */
void end();	             /* uscita dal programma */
char getstring(char *, int); /* funzione che memorizza una stringa limitata */

int gdriver = DETECT, gmode, errorcode;  /* variabili per grafica */
int i;                  /* indice */
short int x,y;          /* posizione cursore */
short int x2, y2;       /* coordinate secondo punto */
short int setcol;       /* colore del pennello */
short int bkcol;        /* colore del background */
short int curcol;	/* colore del cursore */
short int oldc;         /* colore del pixel occupato dal cursore */
FILE *fp;               /* puntatore a struttura file */
char *filename;         /* nome file */
char *fileold;          /* memorizza nome file vecchio in caso di errore */
char buffer[20];        /* buffer di input */
void *picture;          /* punta all' area copiata */
unsigned int dim;       /* dimensione (in pixel) dell' area da copiare */
short int xp, yp;       /* lunghezze rettangolo di paste */

char ch;                /* variabile di input */
char nc[5];             /* stringa per stampa del numero del colore */
short int cont;         /* variabile per la scelta del colore */

main()
{
 char sw;                /* variabile di switch */
 char strcoor[20];       /* stringa per la stampa delle coordinate */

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

 presentazione();               /* call a presentazione */

 setpalette(3, 38);          /* modifica colore 3 in giallo scuro */
 setpalette(9, 11);          /* modifica colore 9 in celeste */
 setpalette(12, 52);         /* modifica colore 12 in arancione */
 setpalette(13, BLACK);      /* modifica colore 13 in nero */
 setpalette(14, 54);         /* modifica colore 14 in giallo */

 setcol = 15;            /* reset variabili */
 bkcol = 0;
 curcol = 15;
 campo();
 x = 320;
 y = 240;
 sprintf(strcoor, "x=%d ; y=%d", x, y);
 outtextxy(512, 19, strcoor);
 settextjustify(CENTER_TEXT, CENTER_TEXT);
 outtextxy(320, 375, "Senza Titolo");
 settextjustify(LEFT_TEXT, TOP_TEXT);
 filename[1] = '';
 putpixel(x, y, curcol);
 oldc = 0;

 while(1)     /* avvio programma */
  {
   sw = getch();
   if(sw == 0)
    {
     sw = getch();
     switch(sw)
      {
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
    }
   else
    {
     switch(sw)
      {
	 case 13 : oldc = setcol;   /* tasto <Invio> */
		   break;
	 case '0': colorpen();
		   break;
	 case '1': background();
		   break;
	 case '2': paint();
		   break;
	 case '3': lin();
		   break;
	 case '4': rect();
		   break;
	 case '5': colorect();
		   break;
	 case '6': circ();
		   break;
	 case '7': ellisse();
		   break;
	 case '8': colorcirc();
		   break;
	 case '9': text();
		   break;
	 case  9 : move();	    /* tasto TAB */
		   break;
	case ESC : end();
		   break;
      }
    }
   setcolor(15);                  /* stampa coordinate x ed y */
   setfillstyle(1, 13);
   bar(508, 14, 619, 31);
   sprintf(strcoor, "x=%d ; y=%d", x, y);
   outtextxy(512, 19, strcoor);
   setcolor(setcol);
  }
}   /* end of main */

void campo()
 {
  setfillstyle(1, 8);
  floodfill(1, 1, 15);
  setcolor(getmaxcolor());

  setfillstyle(1, 0);
  bar3d(159, 119, 481, 361, 0, 0);    /* lavagna */

  rectangle(507,13,620,32);           /* quadrati posizione cursore */
  rectangle(503,9,624,36);
  setfillstyle(1, 13);
  floodfill(504, 10, 15);
  bar(508, 14, 619, 31);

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

  setcolor(15);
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
  for(i=0; i<16; i++)                 /* set colori */
   {
    setfillstyle(1, i);
    bar3d(i*40, 450, (i*40)+39, 479, 0, 0);
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }
  for(i=0; i<12; i++)                /* set stili */
   {
    setfillstyle(i, 15);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 395, nc);
   }
 }  /* end of campo */

void repaint()
 {
  cleardevice();
  setcol = 15;
  setbkcolor(13);
  curcol = 15;
  campo();
  x = 320;
  y = 240;
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  outtextxy(320, 375, "Senza Titolo");
  settextjustify(LEFT_TEXT, TOP_TEXT);
  filename[1] = '';
  putpixel(x, y, curcol);
  oldc = 0;
 }  /* end of repaint */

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
  setfillstyle(1, 8);
  bar(0, 0, 500, 115);
 }    /* end of help */

void save()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; // memorizza primo pixel nei primi 4 bit
	  unsigned char col2 : 4; // memorizza il secondo negli altri 4 bit
	 }  color;
  int xi, yi;                  /* indici di x ed y */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SALVA DISEGNO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Inserisci nome file");
  for(i=2; i<=14; i++)  { gotoxy(i, 4); printf(" "); }
  rectangle(7, 47, 112, 64);
  gotoxy(2, 4);
  strcpy(fileold, filename);
  getstring(filename, 12);

  if(filename[0] == '\0')    /* eventuale uscita */
   {
     strcpy(filename, fileold);
     setfillstyle(1, 8);
     bar(0, 0, 500, 100);
     setcolor(setcol);
     return;
   }

  filename = strupr(filename);
  outtextxy(10, 95, "Salvataggio in corso ...");
  putpixel(x, y, oldc);
  fp = fopen(filename,"wb");
  for(yi=120; yi<=360; yi++)
   {
    for(xi=160; xi<=478; xi=xi+2)
     {
      color.col1 = getpixel(xi, yi); // memorizza nei primi 4 bit di color
      color.col2 = getpixel(xi+1, yi); // memorizza nei secondi 4 bit
      fwrite(&color, sizeof(color), 1, fp); // scrive l'intero byte in un file
     }
   }
  setfillstyle(1, 8);
  bar(0, 0, 500, 110);
  bar(248, 369, 390, 385);
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  outtextxy(320, 375, filename);
  settextjustify(LEFT_TEXT, TOP_TEXT);
  putpixel(x, y, curcol);
  setcolor(setcol);
 }  /* end of save */

void savenow()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; // memorizza primo pixel nei primi 4 bit
	  unsigned char col2 : 4; // memorizza il secondo negli altri 4 bit
	 }  color;
  int xi,yi;                   /* indici di x ed y */

  if(filename[1] == '')
    save();
  else
   {
    setcolor(15);
    outtextxy(5, 5, "Salvataggio in corso ...");
    setcolor(setcol);
    putpixel(x, y, oldc);
    fp = fopen(filename,"wb");
    for(yi=120; yi<=360; yi++)
     {
      for(xi=160; xi<=478; xi=xi+2)
       {
	color.col1 = getpixel(xi, yi); // memorizza nei primi 4 bit di color
	color.col2 = getpixel(xi+1, yi); // memorizza nei secondi 4 bit
	fwrite(&color, sizeof(color), 1, fp); // scrive l'intero byte su file
       }
     }
   }
  putpixel(x, y, curcol);
  setfillstyle(1, 8);
  bar(0, 0, 200, 30);
 }  /* end of savenow */

void load()
 {
  struct {                     /* struttuta di 1 byte contenente due pixel */
	  unsigned char col1 : 4; // memorizza primo pixel nei primi 4 bit
	  unsigned char col2 : 4; // memorizza il secondo negli altri 4 bit
	 }  color;
  int xi, yi;                /* indici di x ed y */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "APRI DISEGNO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Inserisci nome file");
  for(i=2; i<=14; i++)  { gotoxy(i, 4); printf(" "); }
  rectangle(7, 47, 112, 64);
  gotoxy(2, 4);
  strcpy(fileold, filename);
  getstring(filename, 12);

  if(filename[0] == '\0')      /* eventuale uscita */
    {
     strcpy(filename, fileold);
     setfillstyle(1, 8);
     bar(0, 0, 500, 100);
     setcolor(setcol);
     return;
    }

  filename = strupr(filename);
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);
  fp = fopen(filename,"rb");
  if(fp != NULL)
   {
    cleardevice();
    campo();
    for(yi=120; yi<=360; yi++)
     {
      for(xi=160; xi<=478; xi=xi+2)
       {
	fread(&color, sizeof(color), 1, fp);  // leggi il byte sul file
	putpixel(xi, yi, color.col1);   // stampa su video il primo pixel
	putpixel(xi+1, yi, color.col2); // stampa su video il secondo pixel
       }
     }
    oldc = getpixel(x, y);
    putpixel(x, y, curcol);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(320, 375, filename);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    setcolor(setcol);
   }
  else

   {
    strcpy(filename, fileold);
    outtextxy(5, 5, "Il file non esiste");
    outtextxy(5, 15, "Premi un tasto per continuare");
    getch();
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    setcolor(setcol);
   }
 }  /* end of load */

void colorpen()
 {
  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SCEGLI COLORE PENNELLO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Utilizza le frecce direzionali per scegliere il colore");
  outtextxy(10, 40, "e premi <Invio>");
  outtextxy(10, 60, "Premi ESC per non scegliere");

  choosecol();
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);

  setcolor(15);
  if(ch == ESC)
   {
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
      sprintf(nc,"%d  ",i);
     }
    setcolor(setcol);
    return;
   }

  if(ch == 13)
   {
    setcol = cont;
    setcolor(15);
    setfillstyle(1, setcol);
    bar3d(503, 49, 624, 76, 0, 0);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setcolor(setcol);
    putpixel(x, y, curcol);
   }
 }  /* end of colorpen */

void background()
 {
  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SCEGLI COLORE BACKGROUND");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Utilizza le frecce direzionali per scegliere il colore");
  outtextxy(10, 40, "e premi <Invio>");
  outtextxy(10, 60, "Premi ESC per non scegliere");

  choosecolborde();
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);
  setcolor(setcol);
  if(ch == 13)
   {
    bkcol = cont;
    setbkcolor(bkcol);
    if(bkcol == 10 || bkcol == 11 || bkcol == 14 || bkcol == 15)
      curcol = 1;
    else
      curcol = 15;
    putpixel(x, y, curcol);
   }
 }   /* end of background */

void paint()
 {
  short int pcolor, pstyle, pborde;  /* colore, stile, colore bordo */

  putpixel(x, y, oldc);

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DIPINGI SPAZIO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Scegli il colore con cui vuoi colorare");
  outtextxy(10, 65, "Premi ESC per smettere");

  choosecol();

  if(ch == ESC)
   {
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);
    setcolor(setcol);
    return;
   }
  pcolor = cont;
  setcolor(15);
  outtextxy(10, 40, "Scegli lo stile con cui vuoi colorare");
  choosestyle();

  if(ch == ESC)
   {
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);
    setcolor(setcol);
    return;
   }

  pstyle = cont;
  setcolor(15);
  outtextxy(10, 50, "Inserisci il colore del bordo della figura");
  choosecolborde();

  if(ch == ESC)
   {
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    putpixel(x, y, curcol);
    setcolor(setcol);
    return;
   }

  pborde = cont;
  setcolor(15);

  setfillstyle(pstyle, pcolor);
  setviewport(160, 120, 480, 360, 1);
  floodfill(x-160, y-120, pborde);
  setviewport(0, 0, 639, 479, 1);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);
  setcolor(setcol);
  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
 }  /* end of paint */

void lin()
 {
  char strcoor2[20];		 /* stringa per stampa coordinate */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA LINEA");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per tracciare la linea e premi <Invio>");
  outtextxy(10, 65, "Premi ESC per smettere");

  setcolor(setcol);
  putpixel(x, y, oldc);

  x2 = x;
  y2 = y;
  setwritemode(XOR_PUT);
  line(x, y, x2, y2);
  setcolor(15);
  setfillstyle(1, 8);
  bar(508, 84, 619, 101);
  sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
  outtextxy(512, 89, strcoor2);
  setcolor(setcol);
  ch = 200;
  while(ch != 13 && ch != ESC)	     /* traccia linea */
   {
    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      line(x, y, x2, y2);
      movecur();
      line(x, y, x2, y2);
     }
    setcolor(15);
    bar(508, 84, 619, 101);
    sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
    outtextxy(512, 89, strcoor2);
    setcolor(setcol);
   }
  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    line(x, y, x2, y2);
    setwritemode(COPY_PUT);
    oldc = getpixel(x, y);
    putpixel(x, y, curcol);
    return;
   }

  setwritemode(COPY_PUT);
  line(x, y, x2, y2);

  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
 }  /* end of line */

void rect()
 {
  char strcoor2[20];             /* stringa per stampa coordinate */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA RETTANGOLO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per tracciare il rettangolo e premi <Invio>");
  outtextxy(10, 65, "Premi ESC per smettere");

  setcolor(setcol);

  x2 = x;
  y2 = y;
  setwritemode(XOR_PUT);
  rectangle(x, y, x2, y2);
  setcolor(15);
  setfillstyle(1, 8);
  bar(508, 84, 619, 101);
  sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
  outtextxy(512, 89, strcoor2);
  setcolor(setcol);
  ch = 200;
  while(ch != 13 && ch != ESC)      /* traccia rettangolo */
   {
    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      rectangle(x, y, x2, y2);
      movecur();
      rectangle(x, y, x2, y2);
     }
    setcolor(15);
    bar(508, 84, 619, 101);
    sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
    outtextxy(512, 89, strcoor2);
    setcolor(setcol);
   }
  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);

  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    rectangle(x, y, x2, y2);
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    return;
   }

  setwritemode(COPY_PUT);
  rectangle(x, y, x2, y2);

  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
 }  /* end of rect */

void colorect()
 {
  short int rcolor, rstyle;      /* colore e stile del rettangolo */
  char strcoor2[20]; 		 /* stringa per stampa coordinare */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA RETTANGOLO COLORATO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per tracciare il rettangolo e premi <Invio>");
  outtextxy(10, 65, "Premi ESC per smettere");

  setcolor(setcol);

  x2 = x;
  y2 = y;
  setwritemode(XOR_PUT);
  rectangle(x, y, x2, y2);
  setcolor(15);
  setfillstyle(1, 8);
  bar(508, 84, 619, 101);
  sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
  outtextxy(512, 89, strcoor2);
  setcolor(setcol);
  ch = 200;
  while(ch != 13 && ch != ESC)    /* traccia rettangolo da colorare */
   {
    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      rectangle(x, y, x2, y2);
      movecur();
      rectangle(x, y, x2, y2);
     }
    setcolor(15);
    bar(508, 84, 619, 101);
    sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
    outtextxy(512, 89, strcoor2);
    setcolor(setcol);
   }
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    setfillstyle(1, 8);
    bar(0, 0, 450, 100);
    bar(508, 84, 619, 101);
    return;
   }

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 40, "Scegli il colore");
  choosecol();
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);
    setwritemode(COPY_PUT);
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    putpixel(x, y, curcol);
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  rcolor = cont;

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 50, "Scegli lo stile");
  choosestyle();
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    setcolor(setcol);
    rectangle(x, y, x2, y2);
    setwritemode(COPY_PUT);
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    putpixel(x, y, curcol);
    setfillstyle(1, 8);
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  rstyle = cont;

  setwritemode(COPY_PUT);
  setcolor(15);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setcolor(setcol);
  setfillstyle(rstyle, rcolor);
  bar3d(x, y, x2, y2, 0, 0);

  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
  setfillstyle(1, 8);
  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);
 }   /* end of colorect */

void circ()
 {
  double n;       /* angolo del seno e del coseno per regolare il cerchio */
  short int r;    /* raggio del cerchio */
  char setr;      /* variabile di input per regolare il raggio */
  char rstr[15];  /* stringa per la stampa del raggio */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA CERCHIO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa le freccie direzionali per regolare il raggio");
  outtextxy(10, 65, "Premi ESC per smettere");

  setwritemode(XOR_PUT);
  r = 1;
  setcolor(15);
  setfillstyle(1, 8);
  sprintf(rstr, "R = %d", r);
  outtextxy(545, 90, rstr);

  setcolor(setcol);
  for(n=0; n<6.28; n=n+0.01)  /* ciclo for per la stampa del cerchio */
    line(x+r*sin(n), y+r*cos(n), x+r*sin(n), y+r*cos(n));
  while(setr != ESC && setr != 13)
   {
    setr = getch();
    for(n=0; n<6.28; n=n+0.01)
      line(x+r*sin(n), y+r*cos(n), x+r*sin(n), y+r*cos(n));
    if(setr == 0)
     {
      setr = getch();
      if(setr == LEFT)             /* freccia a sinistra */
       {
	r --;
	if(r == 0) r = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	r ++;
	if((x+r > 480) || (x-r < 160) || (y+r > 360) || (y-r < 120))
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
	if((x+r > 480) || (x-r < 160) || (y+r > 360) || (y-r < 120))
	  r = r - 10;
       }
     }
    for(n=0; n<6.28; n=n+0.01)
      line(x+r*sin(n), y+r*cos(n), x+r*sin(n), y+r*cos(n));

    setcolor(15);
    bar(540, 85, 605, 100);
    sprintf(rstr, "R = %d", r);
    outtextxy(545, 90, rstr);
    setcolor(setcol);
   }
  if(setr == ESC)
   {
    for(n=0; n<6.28; n=n+0.01)
      line(x+r*sin(n), y+r*cos(n), x+r*sin(n), y+r*cos(n));
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    bar(540, 85, 605, 100);
    bar(0, 0, 450, 100);
   }
  if(setr == 13)
   {
    for(n=0; n<6.28; n=n+0.01)
      line(x+r*sin(n), y+r*cos(n), x+r*sin(n), y+r*cos(n));
    setwritemode(COPY_PUT);
    circle(x, y, r);         /* stampa definitiva e regolare del cerchio */
    putpixel(x, y, curcol);
    bar(540, 85, 605, 100);
    bar(0, 0, 450, 100);
   }
 }  /* end of circle */

void ellisse()
 {
  double sang, eang;  /* angolo iniziale e finale */
  double n;           /* indice per la stampa dell' arco */
  short int swap;     /* swap angolo iniziale e finale */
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
  outtextxy(10, 60, "PagUp - PagDown - Home - End : Regolano gli angoli di un arco");
  outtextxy(10, 70, "Insert : Scambia la traccia dell' arco");
  outtextxy(10, 90, "Premi ESC per smettere");

  setwritemode(XOR_PUT);
  xr = 1;
  yr = 1;
  sang = 0;
  eang = 6.28;
  setcolor(15);
  setfillstyle(1, 8);
  sprintf(rstr, "Rx = %d", xr);
  outtextxy(545, 85, rstr);
  sprintf(rstr, "Ry = %d", yr);
  outtextxy(545, 95, rstr);
  sprintf(rstr, "à = %1.0fø", sang*360/6.28);
  outtextxy(545, 105, rstr);
  sprintf(rstr, "á = %1.0fø", eang*360/6.28);
  outtextxy(545, 115, rstr);

  setcolor(setcol);
  for(n=sang; n<eang; n=n+0.01)
    line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2), x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
  swap = 0;
  while(setr != ESC && setr != 13)
   {
    setr = getch();
    if(swap == 0)
      for(n=sang; n<eang; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    else
      for(n=eang; n<sang+6.28; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));

    if(setr == 0)
     {
      setr = getch();
      if(setr == LEFT)             /* freccia a sinistra */
       {
	xr --;
	if(xr == 0) xr = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	xr ++;
	if((x+xr > 480) || (x-xr < 160) || (y+yr > 360) || (y-yr < 120))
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
	if((x+xr > 480) || (x-xr < 160) || (y+yr > 360) || (y-yr < 120))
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
	if((x+xr > 480) || (x-xr < 160))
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
	if((y+yr > 360) || (y-yr < 120))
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
     }
    if(swap == 0)
      for(n=sang; n<eang; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    else
      for(n=eang; n<sang+6.28; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));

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
  bar(540, 85, 619, 123);
  bar(0, 0, 500, 100);
  if(setr == ESC)
   {
    if(swap == 0)
      for(n=sang; n<eang; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    else
      for(n=eang; n<sang+6.28; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
   }
  if(setr == 13)
   {
    if(swap == 0)
      for(n=sang; n<eang; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    else
      for(n=eang; n<sang+6.28; n=n+0.01)
	line(x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2),
	     x+xr*sin(n+3.14/2), y+yr*cos(n+3.14/2));
    setwritemode(COPY_PUT);  /* stampa definita dell' ellisse o dell' arco */
    if(swap == 0)
      ellipse(x, y, sang*360/6.28, eang*360/6.28, xr, yr);
    else
      ellipse(x, y, eang*360/6.28, sang*360/6.28, xr, yr);
    putpixel(x, y, curcol);
   }
  setcolor(setcol);
 }     /* end of ellisse */

void colorcirc()
 {
  double n;                 /* angolo del seno e del coseno */
  short int xr, yr;         /* raggio x ed y dell' ellisse */
  short int estyle, ecolor; /* stile e colore dell' ellisse */
  char setr;                /* variabile di input per regolare il raggio */
  char rstr[15];            /* stringa per la stampa del raggio */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "DISEGNA CERCHI ED ELLISSI COLORATI");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i seguenti tasti ");
  outtextxy(10, 40, "Freccie direzionali : aumenta/diminuisce di 1 pixel ");
  outtextxy(10, 50, "ALT + Freccie : aumenta/diminuisce di 10 pixel");
  outtextxy(10, 85, "Premi ESC per smettere");

  putpixel(x, y, oldc);
  setwritemode(XOR_PUT);
  xr = 1;
  yr = 1;
  setcolor(15);
  setfillstyle(1, 8);
  sprintf(rstr, "Rx = %d", xr);
  outtextxy(545, 85, rstr);
  sprintf(rstr, "Ry = %d", yr);
  outtextxy(545, 95, rstr);

  setcolor(setcol);
  for(n=0; n<6.28; n=n+0.01)  /* ciclo for per la stampa del cerchio */
    line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
  while(setr != ESC && setr != 13)
   {
    setr = getch();
    for(n=0; n<6.28; n=n+0.01)
      line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
    if(setr == 0)
     {
      setr = getch();
      if(setr == LEFT)             /* freccia a sinistra */
       {
	xr --;
	if(xr == 0) xr = 1;
       }
      if(setr == RIGHT)            /* freccia a destra */
       {
	xr ++;
	if((x+xr > 480) || (x-xr < 160))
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
	if((y+yr > 360) || (y-yr < 120))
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
	if((x+xr > 480) || (x-xr < 160))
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
	if((y+yr > 360) || (y-yr < 120))
	  yr = yr - 10;
       }
     }
    for(n=0; n<6.28; n=n+0.01)
      line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));

    setcolor(15);
    bar(540, 85, 610, 110);
    sprintf(rstr, "Rx = %d", xr);
    outtextxy(545, 85, rstr);
    sprintf(rstr, "Ry = %d", yr);
    outtextxy(545, 95, rstr);
    setcolor(setcol);
   }
  if(setr == ESC)
   {
    for(n=0; n<6.28; n=n+0.01)
      line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    bar(540, 85, 605, 110);
    bar(0, 0, 500, 100);
    return;
   }

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 60, "Scegli il colore");
  choosecol();
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    for(n=0; n<6.28; n=n+0.01)
      line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(540, 85, 605, 110);
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  ecolor = cont;

  setcolor(15);
  setwritemode(COPY_PUT);
  outtextxy(10, 70, "Scegli lo stile");
  choosestyle();
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    for(n=0; n<6.28; n=n+0.01)
      line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, setcol);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
    setfillstyle(1, 8);
    bar(540, 85, 605, 110);
    bar(0, 0, 500, 100);
    setcolor(setcol);
    return;
   }

  estyle = cont;

  setwritemode(XOR_PUT);
  for(n=0; n<6.28; n=n+0.01)
    line(x+xr*sin(n), y+yr*cos(n), x+xr*sin(n), y+yr*cos(n));
  setwritemode(COPY_PUT);
  setcolor(15);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, setcol);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  setcolor(setcol);
  setfillstyle(estyle, ecolor);
  fillellipse(x, y, xr, yr); /* stampa definitiva e regolare dell' ellisse */

  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);
  bar(508, 84, 619, 110);
 }     /* end of colorcirc */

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
  char sprn[40];         /* stringa per la stampa dei settaggi */
  short int size, dir;   /* dimensione e direzione della stringa */
  char set;		 /* variabile di input */
  short int n;           /* indice */
  short int hj, vj;      /* allineamento orizzontale e verticale */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SCRIVI TESTO");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Batti il testo che vuoi scrivere e premi <Invio>");
  for(i=2; i<=60; i++)  { gotoxy(i, 4); printf(" "); }
  rectangle(7, 47, 480, 64);
  gotoxy(2, 4);
  getstring(string, 58);

  setfillstyle(1, 8);
  bar(0, 0, 500, 100);

  if(string[0] == '\0')
     return;

  outtextxy(5, 80, "Usa le freccie per scegliere la Font e la dimensione");
  outtextxy(5, 90, "e premi <Invio> quando hai finito o Esc per smettere");
  n = 0;
  size = 4;
  sprintf(sprn, "Font:%s   Dimensione:%d", fontname[n], size);
  outtextxy(5, 105, sprn);
  outtextxy(5, 5, string);
  while(set != ESC && set != 13)   /* scelta Font e dimensionoe */
   {
    set = getch();
    bar(0, 0, 500, 75);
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
    setviewport(0, 0, 500, 75, 1);
    if(n == 0)
      settextstyle(DEFAULT_FONT, 0, 0);
    else
      settextstyle(installuserfont(filename[n]), 0, size);
    outtextxy(5, 5, string);
    setviewport(0, 0, 639, 479, 1);
    settextstyle(DEFAULT_FONT, 0, 0);
    sprintf(sprn, "Font:%s   Dimensione:%d", fontname[n], size);
    outtextxy(5, 105, sprn);
   }
  bar(0, 0, 500, 118);

  settextstyle(DEFAULT_FONT, 0, 0);
  if(set == ESC)  return;
  set = 200;
  hj = 0;
  vj = 2;
  outtextxy(5, 80, "Usa le freccie per scegliere l' allineamento del testo");
  outtextxy(5, 90, "dal punto e premi <Invio> o premi ESC per smettere");
  line(256, 60, 264, 60);
  line(260, 56, 260, 64);
  sprintf(sprn, "%s %s", hjust[hj], vjust[vj]);
  outtextxy(260, 60, sprn);
  while(set != 13 && set != ESC)    /* scelta allineamento testo */
   {
    set = getch();
    bar(0, 0, 500, 75);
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
    settextjustify(hj, vj);
    line(256, 60, 264, 60);
    line(260, 56, 260, 64);
    sprintf(sprn, "%s %s", hjust[hj], vjust[vj]);
    outtextxy(260, 60, sprn);
   }
  bar(0, 0, 500, 118);
  if(set == ESC)
   {
    settextstyle(DEFAULT_FONT, 0, 0);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    return;
   }
  set = 200;
  dir = 0;
  settextjustify(LEFT_TEXT, TOP_TEXT);
  outtextxy(5, 80, "Usa i tasti sinistra e destra per scegliere la direzione");
  outtextxy(5, 90, "del testo e premi <Invio> o ESC per smettere");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(20, 20, "Orizzontale");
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
    if(dir == 0)
     {
      settextstyle(DEFAULT_FONT, dir, 0);
      outtextxy(20, 20, "Orizzontale");
     }
    if(dir == 1)
     {
      settextstyle(DEFAULT_FONT, dir, 0);
      outtextxy(60, 1, "Verticale");
     }
   }
  bar(0, 0, 500, 118);
  if(set == ESC)
   {
    settextstyle(DEFAULT_FONT, 0, 0);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    return;
   }
  setcolor(setcol);
    if(n == 0)
      settextstyle(DEFAULT_FONT, dir, 0);
    else
      settextstyle(installuserfont(filename[n]), dir, size);
  settextjustify(hj, vj);
  setviewport(160, 120, 480, 360, 1);
  outtextxy(x-160, y-120, string);      /* stampa definitiva del testo */
  setviewport(0, 0, 639, 479, 1);
  settextstyle(DEFAULT_FONT, 0, 0);
  settextjustify(LEFT_TEXT, TOP_TEXT);
 }   /* end of text */

void select()
 {
  char strcoor2[20];      /* stringa per la stampa delle coordinate */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "SELEZIONA");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per selezionare un area premi <Invio>");
  outtextxy(10, 65, "Premi ESC per smettere");

  setcolor(setcol);

  x2 = x;
  y2 = y;
  setwritemode(XOR_PUT);

  setcolor(15);
  setfillstyle(1, 8);
  bar(508, 84, 619, 101);
  sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
  outtextxy(512, 89, strcoor2);
  setcolor(setcol);
  ch = 200;
  setlinestyle(DOTTED_LINE, 0, 1);
  setcolor(curcol);
  rectangle(x, y, x2, y2);
  while(ch != 13 && ch != ESC)     /* traccia area da selezionare */
   {
    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      setlinestyle(DOTTED_LINE, 0, 1);
      setcolor(curcol);
      rectangle(x, y, x2, y2);
      movecur();
      rectangle(x, y, x2, y2);
     }
    setcolor(15);
    bar(508, 84, 619, 101);
    sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
    outtextxy(512, 89, strcoor2);
   }
  if(ch == ESC)
   {
    setwritemode(XOR_PUT);
    rectangle(x, y, x2, y2);
    setwritemode(COPY_PUT);
    putpixel(x, y, curcol);
    bar(0, 0, 450, 100);
    bar(508, 84, 619, 101);
    setlinestyle(SOLID_LINE, 0, 1);
    return;
   }

  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);
  outtextxy(5, 5, "Scegli un opzione:");
  outtextxy(5, 15, "1. Copia area selezionata");
  outtextxy(5, 25, "2. Taglia area selezionata");
  outtextxy(5, 35, "CANC. Cancella area selezionata");
  outtextxy(5, 45, "ESC. Esci dalla modalit…");
  ch = getch();
  bar(0, 0, 450, 100);
  setcolor(curcol);
  rectangle(x, y, x2, y2);
  setlinestyle(SOLID_LINE, 0, 1);
  if(ch == '1') copy();
  if(ch == '2') cut();
  if(ch == 0)
   {
    ch = getch();
    if(ch == 83)  cancel();   /* tasto CANC */
   }

  setwritemode(COPY_PUT);
  setcolor(setcol);
  putpixel(x, y, curcol);
 }    /* end of select */

void copy()
 {
  xp = x - x2;
  if(xp < 0)  xp = xp * (-1);
  yp = y - y2;
  if(yp < 0)  yp = yp * (-1);
  free(picture);
  putpixel(x, y, oldc);
  dim = imagesize(x, y, x2, y2);
  picture = malloc(dim);
  getimage(x, y, x2, y2, picture);    /* copia area selezionata */
 }  /* end of copy */

void cut()
 {
  xp = x - x2;
  if(xp < 0)  xp = xp * (-1);
  yp = y - y2;
  if(yp < 0)  yp = yp * (-1);
  free(picture);
  putpixel(x, y, oldc);
  dim = imagesize(x, y, x2, y2);
  picture = malloc(dim);
  getimage(x, y, x2, y2, picture); // copia area selezionata e cancellazione
  if(x < x2 && y < y2)  putimage(x, y, picture, XOR_PUT);
  if(x > x2 && y < y2)  putimage(x2, y, picture, XOR_PUT);
  if(x > x2 && y > y2)  putimage(x2, y2, picture, XOR_PUT);
  if(x < x2 && y > y2)  putimage(x, y2, picture, XOR_PUT);
 }   /* end of cut */

void cancel()
 {
  setfillstyle(1, 0);
  bar(x, y, x2, y2);       /* eliminazione area selezionata */
 }   /* end of cancel */

void paste()
 {
  char strcoor2[20];    /* stringa per la stampa delle coordinate */

  setcolor(15);
  settextstyle(TRIPLEX_FONT, 0, 2);
  outtextxy(10, 1, "INCOLLA IMMAGINE");
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(10, 30, "Usa i tasti per spostare l' area e premi <Invio>");
  outtextxy(10, 65, "Premi ESC per smettere");

  x2 = x;
  if(x2+xp > 480) x2 = 480 - xp;
  y2 = y;
  if(y2+yp > 360) y2 = 360 - yp;

  putpixel(x, y, oldc);
  setcolor(15);
  setfillstyle(1, 8);
  bar(508, 84, 619, 101);
  sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
  outtextxy(512, 89, strcoor2);
  setcolor(setcol);
  setwritemode(XOR_PUT);
  setlinestyle(DOTTED_LINE, 0, 1);
  rectangle(x2, y2, x2+xp, y2+yp);
  putimage(x2, y2, picture, XOR_PUT);
  ch = 200;
  while(ch != 13 && ch != ESC)      /* sposta area copiata */
   {
    ch = getch();
    if(ch == 0)
     {
      ch = getch();
      rectangle(x2, y2, x2+xp, y2+yp);
      putimage(x2, y2, picture, XOR_PUT);
      if(ch == DOWN)  { y2 ++;  if(y2+yp == 361) y2 --; }  // freccia in giu
      if(ch == RIGHT)  { x2 ++;  if(x2+xp == 481) x2 --; } // freccia a destra
      if(ch == UP)  { y2 --;  if(y2 == 119) y2 = 120; }    // freccia in su
      if(ch == LEFT)  { x2 --;  if(x2 == 159) x2 = 160; }  // freccia a sinistra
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
      rectangle(x2, y2, x2+xp, y2+yp);
      putimage(x2, y2, picture, XOR_PUT);
     }
    setcolor(15);
    bar(508, 84, 619, 101);
    sprintf(strcoor2, "x=%d ; y=%d", x2, y2);
    outtextxy(512, 89, strcoor2);
   }
  bar(0, 0, 450, 100);
  bar(508, 84, 619, 101);
  setcolor(setcol);
  if(ch == ESC)
   {
    rectangle(x2, y2, x2+xp, y2+yp);
    setwritemode(COPY_PUT);
    setlinestyle(SOLID_LINE, 0, 1);
    putimage(x2, y2, picture, XOR_PUT);
    return;
   }
  rectangle(x2, y2, x2+xp, y2+yp);
  setwritemode(COPY_PUT);
  setlinestyle(SOLID_LINE, 0, 1);
  putimage(x2, y2, picture, COPY_PUT);   /* stampa definitiva dell' area */
  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
 }    /* end of paste */

void move()
 {
  short int xm, ym;     /* coordinate x ed y */

  setcolor(setcol);

  for(i=2; i<=60; i++)  { gotoxy(i, 2); printf(" "); }
  for(i=2; i<=60; i++)  { gotoxy(i, 3); printf(" "); }
  for(i=2; i<=60; i++)  { gotoxy(i, 4); printf(" "); }
  rectangle(7, 15, 480, 64);
  gotoxy(2, 2);
  printf("POSIZIONA CURSORE (valori compresi tra 160/480 e 120/360)\n");
  while(xm < 160 || xm > 480)
   {
    gotoxy(10, 3);
    printf("     ");
    gotoxy(2, 3);
    printf("Dammi x:");
    xm = atoi (gets (buffer));
   }
  while(ym < 120 || ym > 360)
   {
    gotoxy(10, 4);
    printf("     ");
    gotoxy(2, 4);
    printf("Dammi y:");
    ym = atoi (gets (buffer));
   }
  putpixel(x, y, oldc);
  x = xm;
  y = ym;
  oldc = getpixel(x, y);
  putpixel(x, y, curcol);
  setfillstyle(1, 8);
  bar(0, 0, 500, 100);
 }  /* end of move */

void choosecol()
 {
  cont = 0;
  setcolor(cont);
  outtextxy(15, 440, "0");
  ch = 200;
  setcolor(15);
  for(i=0; i<12; i++)               /* set stili */
   {
    setfillstyle(i, cont);
    bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
   }
  while(ch != ESC && ch != 13)	     /* scelta colore */
   {
    ch = getch();
    if(ch == 0)
     {
      setcolor(15);
      sprintf(nc, "%d ", cont);
      outtextxy((cont*40)+15, 440, nc);
      ch = getch();
      if(ch == RIGHT)                   /* freccia a destra */
       {
	cont ++;
	if(cont == 16) cont = 0;
	setcolor(cont);
	if(cont == 8) setcolor(13);
	if(cont == 15) setcolor(7);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 440, nc);
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	cont --;
	if(cont < 0) cont = 15;
	setcolor(cont);
	if(cont == 8) setcolor(13);
	if(cont == 15) setcolor(7);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 440, nc);
       }
     }
    setcolor(15);
    for(i=0; i<12; i++)               /* set stili */
     {
      setfillstyle(i, cont);
      bar3d(i*40, 405, (i*40)+39, 434, 0, 0);
     }
   }
  for(i=0; i<16; i++)                 /* set colori */
   {
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }
 }   /* end of choosecol */

void choosestyle()
 {
  cont = 0;
  setcolor(cont);
  outtextxy(15, 395, "0");
  ch = 200;
  while(ch != ESC && ch != 13)	   /* scelta stile */
   {
    ch = getch();
    if(ch == 0)
     {
      setcolor(15);
      sprintf(nc, "%d ", cont);
      outtextxy((cont*40)+15, 395, nc);
      ch = getch();
      if(ch == RIGHT)                   /* freccia a destra */
       {
	cont ++;
	if(cont == 12) cont = 0;
	setcolor(13);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 395, nc);
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	cont --;
	if(cont < 0) cont = 11;
	setcolor(13);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 395, nc);
       }
     }
   }
  setcolor(15);
  outtextxy((cont*40)+15, 395, nc);
 }   /* end of choosestyle */

void choosecolborde()
 {
  cont = 0;
  setcolor(cont);
  outtextxy(15, 440, "0");
  ch = 200;
  while(ch != ESC && ch != 13)	     /* scelta colore */
   {
    ch = getch();
    if(ch == 0)
     {
      setcolor(15);
      sprintf(nc, "%d ", cont);
      outtextxy((cont*40)+15, 440, nc);
      ch = getch();
      if(ch == RIGHT)                   /* freccia a destra */
       {
	cont ++;
	if(cont == 16) cont = 0;
	setcolor(cont);
	if(cont == 8) setcolor(13);
	if(cont == 15) setcolor(7);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 440, nc);
       }
      if(ch == LEFT)                   /* freccia a sinistra */
       {
	cont --;
	if(cont < 0) cont = 15;
	setcolor(cont);
	if(cont == 8) setcolor(13);
	if(cont == 15) setcolor(7);
	sprintf(nc, "%d ", cont);
	outtextxy((cont*40)+15, 440, nc);
       }
     }
   }
  setcolor(15);
  for(i=0; i<16; i++)                 /* set colori */
   {
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }
 }   /* end of choosecolborde */

void movecur()
 {
  if(ch == DOWN)  { y2 ++;  if(y2 == 361) y2 = 360; }  // freccia in giu
  if(ch == UP)  { y2 --;  if(y2 == 119) y2 = 120; }    // freccia in su
  if(ch == RIGHT)  { x2 ++;  if(x2 == 481) x2 = 480; } // freccia a destra
  if(ch == LEFT)  { x2 --;  if(x2 == 159) x2 = 160; }  // freccia a sinistra
  if(ch == HOME)             /* tasto Home */
   {
    x2 --;  y2 --;
    if(x2 == 159) x2 = 160;
    if(y2 == 119) y2 = 120;
   }
  if(ch == PAGUP)             /* tasto PagUp */
   {
    x2 ++;  y2 --;
    if(x2 == 481) x2 = 480;
    if(y2 == 119) y2 = 120;
   }
  if(ch == PAGDN)             /* tasto PagDown */
   {
    x2 ++;  y2 ++;
    if(x2 == 481) x2 = 480;
    if(y2 == 361) y2 = 360;
   }
  if(ch == END)             /* tasto End */
   {
    x2 --;  y2 ++;
    if(x2 == 159) x2 = 160;
    if(y2 == 361) y2 = 360;
   }
 }    /* end of movecur */

char getstring(char *string, int max)
 {
  unsigned char ch; /* carattere per battere il testo della della stringa */
  int nc;           /* contatore dei caratteri battuti */
  int curx, cury;   /* posizione iniziale cursore */

  curx = wherex();
  cury = wherey();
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

    if(ch == 13)         /* se viene premuto INVIO viene aggiunto uno \0 */
      string[nc] = '\0'; /* alla stringa per indicarne la fine           */

    if(ch == 27)         /* se viene premuto ESC la stringa Š annulata */
      string[0] = '\0';
   }
  printf("\n");
  return(*string);
 }


void end()
 {
  char conf;		/* conferma uscita */

  setcolor(15);
  outtextxy(5, 5, "Vuoi uscire ?");    /* tasto ESC */
  outtextxy(5, 15, "Premi ESC per uscire o un altro tasto per continuare");
  conf = getch();
  if(conf != ESC)
   {
    setfillstyle(1, 8);
    bar(0, 0, 500, 50);
    setcolor(setcol);
    return;
   }
  free(picture);
  closegraph();
  textmode(C80);
  exit(0);
 }    /* end program */

void presentazione()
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
    getch();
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
    getch();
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
    getch();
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
    getch();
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
    getch();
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
    getch();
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
    getch();
    free(text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    settextstyle(DEFAULT_FONT, 0, 0);
    cleardevice();
    return;
   }

  setcolor(7);
  settextstyle(installuserfont("trip.chr"), 0, 5);
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  outtextxy(315, 255, "2.0");

  setcolor(15);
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

  for(i=8; i>=5; i--)
   {
    setcolor(0);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i);
    outtextxy(300, 350, "by Diego Pettisani");
    setcolor(15);
    settextstyle(TRIPLEX_FONT, HORIZ_DIR, i-1);
    outtextxy(300, 350, "by Diego Pettisani");
    delay(50);
   }

  free(text);
  settextjustify(LEFT_TEXT, TOP_TEXT);
  settextstyle(DEFAULT_FONT, 0, 0);
  outtextxy(480, 460, "Copyright (c) 1995");
  getch();
  cleardevice();
 }  /* end of presentazione */