#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <string.h>

void campo();      /* preparazione schermo */
void clean();      /* pulitura scritte di input */
void repaint();    /* reset schermo e variabili */
void load();       /* apri disegno */
void save();       /* salva disegno */
void savenow();    /* salvataggio veloce disegno */
void paint();      /* dipingi spazio */
void colorpen();   /* cambio colore pennello */
void line();       /* disegna linea */
void rect();       /* disegna rettangolo */
void circle();     /* disegna cerchio */
void ellisse();    /* disegna archi ed ellissi */
void text();       /* scrivi testo */
void cleantext();  /* cancella un carattere in modalit… testo **/
void move();       /* sposta cursore */

int gdriver = DETECT, gmode, errorcode;  /* variabili per grafica */
int i;                  /* indice */
int x,y;                /* posizione cursore */
short int setcol;       /* colore del pennello */
int cold;               /* colore del pixel occupato dal cursore */
FILE *fp;               /* puntatore a struttura file */
char color;             /* colore pixel da scrivere o leggere sul file */
char filename[15];      /* nome file */
char fileold[15];       /* memorizza nome file vecchio in caso di errore */
char buffer[20];        /* buffer di input */

char ch;          /* variabili usate in text() e in cleantext() */
char swap[5];
int xt, yt;

main()
{
 char sw;         /* variabile di switch */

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

 setcol = 15;            /* reset variabili */
 campo();
 x = 320;
 y = 240;
 gotoxy(65,2);
 printf("x=%d ; y=%d",x,y);
 gotoxy(35,24);
 printf("Senza Titolo");
 filename[1] = '';
 putpixel(x, y, setcol);
 cold = 0;

 while(!kbhit())                /* presentazione iniziale */
  {
   gotoxy(30,4);
   printf("Turbo Paint C++ Ver. 1.0");
   gotoxy(33,5);
   printf("by Diego Pettisani");
   gotoxy(33,6);
   printf("Copyright (c) 1995");
  }
 gotoxy(30,4);                  /* pulita scritte presentazione */
 for(i=0; i<30; i++) printf(" ");
 gotoxy(33,5);
 for(i=0; i<25; i++) printf(" ");
 gotoxy(33,6);
 for(i=0; i<25; i++) printf(" ");

 while(1)     /* avvio programma */
  {
   sw = getch();
   if(sw == 0)
    {
     sw = getch();
     switch(sw)
      {
	 case 80 : putpixel(x, y, cold);     /* freccia in gi— */
		   y ++;
		   if(y == 361) y = 360;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 72 : putpixel(x, y, cold);     /* freccia in su */
		   y --;
		   if(y == 119) y = 120;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 77 : putpixel(x, y, cold);     /* freccia a destra */
		   x ++;
		   if(x == 481) x = 480;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 75 : putpixel(x, y, cold);     /* freccia a sinistra */
		   x --;
		   if(x == 159) x = 160;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 71 : putpixel(x, y, cold);     /* Tasto Home */
		   x --;
		   y --;
		   if(x == 159) x = 160;
		   if(y == 119) y = 120;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 73 : putpixel(x, y, cold);     /* Tasto Pag Up */
		   x ++;
		   y --;
		   if(x == 481) x = 480;
		   if(y == 119) y = 120;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 81 : putpixel(x, y, cold);     /* Tasto Pag Down */
		   x ++;
		   y ++;
		   if(x == 481) x = 480;
		   if(y == 361) y = 360;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case 79 : putpixel(x, y, cold);     /* Tasto End */
		   x --;
		   y ++;
		   if(x == 159) x = 160;
		   if(y == 361) y = 360;
		   cold = getpixel(x, y);
		   putpixel(x, y, setcol);
		   break;
	 case -96: y ++;            /* freccia in gi— + ALT */
		   if(y == 361) y = 360;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case-104: y --;            /* freccia in su + ALT */
		   if(y == 119) y = 120;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case -99: x ++;            /* freccia a destra + ALT */
		   if(x == 481) x = 480;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case-101: x --;            /* freccia a sinistra + ALT */
		   if(x == 159) x = 160;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case-105: x --;            /* Home + ALT */
		   y --;
		   if(x == 159) x = 160;
		   if(y == 119) y = 120;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case-103: x ++;            /* Pag Up + ALT */
		   y --;
		   if(x == 481) x = 480;
		   if(y == 119) y = 120;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case -95: x ++;            /* Pag Down + ALT */
		   y ++;
		   if(x == 481) x = 480;
		   if(y == 361) y = 360;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case -97: x --;            /* End + ALT */
		   y ++;
		   if(x == 159) x = 160;
		   if(y == 361) y = 360;
		   putpixel(x, y, setcol);
		   cold = setcol;
		   break;
	 case 59 : repaint();       /* tasto F1 */
		   break;
	 case 60 : load();          /* tasto F2 */
		   break;
	 case 61 : save();          /* tasto F3 */
		   break;
	 case 62 : savenow();       /* tasto F4 */
		   break;
      }
    }
   else
    {
     switch(sw)
      {
	 case 13 : cold = getpixel(x, y);   /* tasto <Invio> */
		   break;
	 case '1': colorpen();
		   break;
	 case '2': paint();
		   break;
	 case '3': line();
		   break;
	 case '4': rect();
		   break;
	 case '5': circle();
		   break;
	 case '6': ellisse();
		   break;
	 case '7': text();
		   break;
	 case '8': move();
		   break;
	 case 27 : closegraph;                 /* tasto ESC */
		   textmode(C80);
		   return(0);
      }
    }
   gotoxy(65,2);
   printf("x=%d ; y=%d",x,y);
  }
}   /* end of main */

void campo()
 {
  char nc[5];     /* numero del colore */

  setcolor(getmaxcolor());

  rectangle(159, 119, 481, 361);    /* lavagna */

  rectangle(507,13,620,32);         /* quadrati posizione cursore */
  rectangle(503,9,624,36);

  rectangle(503,49,624,76);         /* colore pennello */
  setfillstyle(SOLID_FILL, setcol);
  floodfill(504, 50, 15);

  gotoxy(1,9);                      /* tasti */
  printf("   - TASTI FILE -\n");
  printf("F1:Nuovo\n");
  printf("F2:Apri\n");
  printf("F3:Salva con nome\n");
  printf("F4:Salva\n");
  printf(" - TASTI PENNELLO -\n");
  printf("Invio:Scrivi Pixel\n");
  printf("Freccie:Cursore\n");
  printf("Freccie+ALT:Traccia\n");
  printf("Home,PagUp,PagDown,\n");
  printf("End:Muovono in Dia-\n");
  printf("gonale\n");
  printf("Home,PagUp,PagDown,\n");
  printf("End+ALT:Tracciano\n");
  printf("in Diagonale\n");
  gotoxy(62,9);
  printf(" - TASTI OPZIONI -");
  gotoxy(62,10);
  printf("1:Colore Pennello");
  gotoxy(62,11);
  printf("2:Dipingi Spazio");
  gotoxy(62,12);
  printf("3:Disegna Linea");
  gotoxy(62,13);
  printf("4:Rettangolo");
  gotoxy(62,14);
  printf("5:Disegna Cerchio");
  gotoxy(62,15);
  printf("6:Ellissi e Archi");
  gotoxy(62,16);
  printf("7:Scrivi Testo");
  gotoxy(62,17);
  printf("8:Posiziona Cursore");

  for(i=0; i<16; i++)               /* set colori */
   {
    rectangle(i*40, 450, (i*40)+39, 479);
    setfillstyle(SOLID_FILL, i);
    floodfill((i*40)+1, 451, getmaxcolor());
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 440, nc);
   }
  for(i=0; i<12; i++)               /* set stili */
   {
    rectangle(i*40, 405, (i*40)+39, 434);
    setfillstyle(i, 7);
    floodfill((i*40)+1, 406, getmaxcolor());
    sprintf(nc,"%d  ",i);
    outtextxy((i*40)+15, 395, nc);
   }
 }  /* end of campo */

void clean()
 {
  gotoxy(1, 1);         /* pulita scritte */
  for(i=0; i<62; i++) printf(" ");
  printf("\n");
  for(i=0; i<50; i++) printf(" ");
  printf("\n");
  for(i=0; i<30; i++) printf(" ");
  printf("\n");
  for(i=0; i<30; i++) printf(" ");
  printf("\n");
  for(i=0; i<26; i++) printf(" ");
  printf("\n");
  for(i=0; i<26; i++) printf(" ");
  printf("\n");
  for(i=0; i<21; i++) printf(" ");
  printf("\n");
  for(i=0; i<15; i++) printf(" ");
 }  /* end of clean */

void repaint()
 {
  cleardevice();
  setcol = 15;
  campo();
  x = 320;
  y = 240;
  gotoxy(65,2);
  printf("x=%d ; y=%d", x, y);
  gotoxy(35,24);
  printf("Senza Titolo");
  filename[1] = '';
  putpixel(x, y, setcol);
  cold = 0;
 }  /* end of repaint */

void load()
 {
  int xi, yi;           /* indici di x ed y */

  strcpy(fileold, filename);
  gotoxy(1,1);
  printf("APRI DISEGNO\n");
  printf("Inserisci nome file:");
  gets(filename);
  fp = fopen(filename,"rb");
  if(fp != NULL)
   {
    cleardevice();
    campo();
    for(yi=120; yi<=360; yi++)
     {
      for(xi=160; xi<=480; xi++)
       {
	fread(&color, sizeof(color), 1, fp);
	putpixel(xi, yi, color);
       }
     }
    cold = getpixel(x, y);
    gotoxy(35,24);
    printf("              ");
    gotoxy(37,24);
    printf("%s",filename);
    clean();
   }
  else
   {
    strcpy(filename, fileold);
    printf("Il file non esiste");
    printf("\nPremi un tasto\a");
    getch();
    clean();
   }
 }  /* end of load */

void save()
 {
  int xi, yi;         /* indici di x ed y */

  gotoxy(1,1);
  printf("SALVA DISEGNO\n");
  printf("Inserisci nome file:");
  gets(filename);
  printf("Salvataggio in corso ...");
  fp = fopen(filename,"wb");
  for(yi=120; yi<=360; yi++)
   {
    for(xi=160; xi<=480; xi++)
     {
      if((xi == x) && (yi == y))
	color = cold;
      else
	color = getpixel(xi, yi);
      fwrite(&color, sizeof(color), 1, fp);
     }
   }
  gotoxy(35,24);
  printf("              ");
  gotoxy(37,24);
  printf("%s",filename);
  clean();
 }  /* end of save */

void savenow()
 {
  int xi,yi;           /* indici di x ed y */

  if(filename[1] == '')
    save();
  else
   {
    gotoxy(1, 1);
    printf("Salvataggio in corso ...");
    fp = fopen(filename,"wb");
    for(yi=120; yi<=360; yi++)
     {
      for(xi=160; xi<=480; xi++)
       {
	if((xi == x) && (yi == y))
	  color = cold;
	else
	  color = getpixel(xi, yi);
	fwrite(&color, sizeof(color), 1, fp);
       }
     }
   }
  clean();
 }  /* end of savenow */

void paint()
 {
  short int pcolor, pstyle, pborde;  /* colore, stile, colore bordo */

  putpixel(x, y, cold);
  gotoxy(1, 1);
  printf("DIPINGI SPAZIO\n");
  printf("Scegli il colore:");
  pcolor = atoi (gets (buffer));
  printf("Scegli lo stile:");
  pstyle = atoi (gets (buffer));
  printf("Dimmi il colore del bordo:");
  pborde = atoi (gets (buffer));
  setfillstyle(pstyle, pcolor);
  floodfill(x, y, pborde);
  cold = getpixel(x, y);
  clean();
 }  /* end of paint */

void colorpen()
 {
  gotoxy(1, 1);
  printf("Scegli il colore del pennello:");
  setcol = atoi (gets (buffer));     /* colore pennello */
  setcolor(setcol);
  rectangle(503,49,624,76);
  setfillstyle(SOLID_FILL, setcol);
  floodfill(504, 50, setcol);
  gotoxy(1, 1);
  for(i=0; i<50; i++) printf(" ");
  putpixel(x, y, setcol);
 }  /* end of colorpen */

void line()
 {
  short int x1, y1;           /* coordinate primo punto */
  short int x2, y2;           /* coordinate secondo punto */

  setcolor(setcol);
  gotoxy(1, 1);
  printf("LINEA (valori compresi tra 160/480 e 120/360)\n");
  while(x1 < 160 || x1 > 480)
   {
    gotoxy(10, 2);
    printf("     ");
    gotoxy(1, 2);
    printf("Dammi x1:");
    x1 = atoi (gets (buffer));
   }
  while(y1 < 120 || y1 > 360)
   {
    gotoxy(10, 3);
    printf("     ");
    gotoxy(1, 3);
    printf("Dammi y1:");
    y1 = atoi (gets (buffer));
   }
  while(x2 < 160 || x2 > 480)
   {
    gotoxy(10, 4);
    printf("     ");
    gotoxy(1, 4);
    printf("Dammi x2:");
    x2 = atoi (gets (buffer));
   }
  while(y2 < 120 || y2 > 360)
   {
    gotoxy(10, 5);
    printf("     ");
    gotoxy(1, 5);
    printf("Dammi y2:");
    y2 = atoi (gets (buffer));
   }
  line(x1, y1, x2, y2);
  clean();
 }  /* end of line */

void rect()
 {
  short int x1, y1;           /* coordinate primo punto */
  short int x2, y2;           /* coordinate secondo punto */

  setcolor(setcol);
  gotoxy(1, 1);
  printf("RETTANGOLO (valori compresi tra 160/480 e 120/360)\n");
  while(x1 < 160 || x1 > 480)
   {
    gotoxy(10, 2);
    printf("     ");
    gotoxy(1, 2);
    printf("Dammi x1:");
    x1 = atoi (gets (buffer));
   }
  while(y1 < 120 || y1 > 360)
   {
    gotoxy(10, 3);
    printf("     ");
    gotoxy(1, 3);
    printf("Dammi y1:");
    y1 = atoi (gets (buffer));
   }
  while(x2 < 160 || x2 > 480)
   {
    gotoxy(10, 4);
    printf("     ");
    gotoxy(1, 4);
    printf("Dammi x2:");
    x2 = atoi (gets (buffer));
   }
  while(y2 < 120 || y2 > 360)
   {
    gotoxy(10, 5);
    printf("     ");
    gotoxy(1, 5);
    printf("Dammi y2:");
    y2 = atoi (gets (buffer));
   }
  rectangle(x1, y1, x2, y2);
  clean();
 }  /* end of rect */

void circle()
 {
  int xc, yc, r;    /* coordinate x ed y e raggio del cerchio */

  setcolor(setcol);
  gotoxy(1, 1);
  printf("DISEGNA CERCHIO (valori compresi tra 160/480, 120/360 e < 120)");
  while(xc < 160 || xc > 480)
   {
    gotoxy(9, 2);
    printf("     ");
    gotoxy(1, 2);
    printf("Dammi x:");
    xc = atoi (gets (buffer));
   }
  while(yc < 120 || yc > 360)
   {
    gotoxy(9, 3);
    printf("     ");
    gotoxy(1, 3);
    printf("Dammi y:");
    yc = atoi (gets (buffer));
   }
  r = 400;
  while(r > 120)
   {
    gotoxy(14, 4);
    printf("     ");
    gotoxy(1, 4);
    printf("Dammi raggio:");
    r = atoi (gets (buffer));
   }
  if((xc + r > 480) || (xc - r < 160) || (yc + r > 360) || (yc - r < 120))
   {
    printf("Cerchio troppo grande");
    printf("\nPremi un tasto\a");
    getch();
   }
  else
    circle(xc, yc, r);
  clean();
 }  /* end of circle */

void ellisse()
 {
  int xe, ye;         /* coordinate x ed y del ellisse o arco */
  int sang, eang;     /* angolo iniziale e finale */
  int xr, yr;         /* raggio di x e raggio di y */

  setcolor(setcol);
  gotoxy(1, 1);
  printf("ELLISSI E ARCHI (valori MAX tra 160/480, 120/360 e < 120)\n");
  while(xe < 160 || xe > 480)
   {
    gotoxy(9, 2);
    printf("     ");
    gotoxy(1, 2);
    printf("Dammi x:");
    xe = atoi (gets (buffer));
   }
  while(ye < 120 || ye > 360)
   {
    gotoxy(9, 3);
    printf("     ");
    gotoxy(1, 3);
    printf("Dammi y:");
    ye = atoi (gets (buffer));
   }
  gotoxy(1, 4);
  printf("Dammi angolo iniziale:");
  sang = atoi (gets (buffer));
  printf("Dammi angolo finale:");
  eang = atoi (gets (buffer));
  xr = 400;
  while(xr > 120)
   {
    gotoxy(16, 6);
    printf("     ");
    gotoxy(1, 6);
    printf("Dammi raggio x:");
    xr = atoi (gets (buffer));
   }
  yr = 400;
  while(yr > 120)
   {
    gotoxy(16, 7);
    printf("     ");
    gotoxy(1, 7);
    printf("Dammi raggio y:");
    yr = atoi (gets (buffer));
   }
  ellipse(xe, ye, sang, eang, xr, yr);
  clean();
 }  /* end of ellisse */

void text()
 {
  setcolor(setcol);
  gotoxy(1, 1);
  printf("SCRIVI TESTO\n");
  printf("Premi ESC per uscire dalla modalit… testo");
  xt = x;
  yt = y;
  ch = 222;
  while(ch != 27)
   {
    ch = getch();
    if(ch == 13)
     {
      yt = yt + 10;
      if(yt > 350)
       {
	printf("\a");
	yt = yt - 10;
       }
      else
	xt = x;
     }
    if(ch == 8)         /* tasto Back Space */
     {
      cleantext();
     }
    if(ch != 13 && ch != 8)
     {
      sprintf(swap,"%c",ch);
      outtextxy(xt, yt, swap);
      xt = xt + 8;
      if(xt > 480)
       {
	printf("\a");
	cleantext();
       }
     }
   }
  cleantext();
  clean();
 }  /* end of text */

void cleantext()
 {
  xt = xt - 8;
  if(xt < x)
   {
    xt = xt + 8;
    printf("\a");
   }
  else
   {
    setcolor(8);
    setfillstyle(1, 0);
    rectangle(xt, yt, xt+8, yt+10);
    floodfill(xt+2, yt+2, 8);
    setcolor(0);
    rectangle(xt, yt, xt+8, yt+10);
    setcolor(15);
    rectangle(159, 119, 481, 361);
    setcolor(setcol);
   }
 }  /* end of cleantext */

void move()
 {
  short int xm, ym;     /* coordinate x ed y */

  setcolor(setcol);
  gotoxy(1, 1);
  printf("POSIZIONA CURSORE (valori compresi tra 160/480 e 120/360)\n");
  while(xm < 160 || xm > 480)
   {
    gotoxy(9, 2);
    printf("     ");
    gotoxy(1, 2);
    printf("Dammi x:");
    xm = atoi (gets (buffer));
   }
  while(ym < 120 || ym > 360)
   {
    gotoxy(9, 3);
    printf("     ");
    gotoxy(1, 3);
    printf("Dammi y:");
    ym = atoi (gets (buffer));
   }
  putpixel(x, y, cold);
  x = xm;
  y = ym;
  cold = getpixel(x, y);
  putpixel(x, y, setcol);
  clean();
 }  /* end of move */