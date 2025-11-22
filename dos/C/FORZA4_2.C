#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define UOMO 1
#define CPU 2

#define LEFT 75
#define RIGHT 77
#define ESC 27

void InizializzaValori();      /* inizializza i valori del tavolo e di top */
void StampaTavolo();           /* funzione che stampa il tabellone */
void InserisciPedina(int pos, int pl); /* funzione per l'inserimento delle pedine */
int ControllaVittoria(int pl); /* controllo partita */
void StampaVittoria(int pl);   /* stampa messaggio di vittoria */
int TavoloPieno();             /* controlla se il tavolo Š pieno */
void StampaMessaggioFinale();  /* stampa un messaggio conclusivo */
void StampaPedina(int, int, int);  /* funzione per la stampa di una pedina */
int MossaComputer();           /* restituisce la mossa del computer */

int top[7];
int tavolo[6][7];

main()
 {
  int gdriver = DETECT, gmode, errorcode;  /* variabile per la grafica */
  int pos;      /* posizione pedina */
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

  StampaTavolo();
  pos = 3;
  StampaPedina(315, 25, UOMO);
  InizializzaValori();

  while(1)
   {
    sw = getch();
    setcolor(0);
    setfillstyle(1, 0);
    fillellipse(65*pos+120, 25, 25, 25);    /* cancella pedina precedente */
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
	 case 13 : if(top[pos] != 0) {          /* tasto INVIO */
		       InserisciPedina(pos, UOMO);
		       if(ControllaVittoria(UOMO)) {
			   StampaVittoria(UOMO);
			   getch();
			   StampaTavolo();
			   InizializzaValori();
		       }
		       if(TavoloPieno()) {
			   StampaMessaggioFinale();
			   getch();
			   StampaTavolo();
			   InizializzaValori();
		       }

		       InserisciPedina(MossaComputer(), CPU);
		       if(ControllaVittoria(CPU)) {
			   StampaVittoria(CPU);
			   getch();
			   StampaTavolo();
			   InizializzaValori();
		       }
		       if(TavoloPieno()) {
			   StampaMessaggioFinale();
			   getch();
			   StampaTavolo();
			   InizializzaValori();
		       }

		       pos = 3;
		   }
		   break;
	 case 27 : closegraph();        /* tasto ESC */
		   exit(0);
	}
      }
    StampaPedina(65*pos+120, 25, UOMO);
   }
 }   /* end of main */

void StampaTavolo()
{
  int i, j;     /* variabili indice */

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
}  /* end of StampaTavolo */

void InserisciPedina(int pos, int pl)
{
  int i;

  for(i=0; i<top[pos]; i++) {
     setfillstyle(1, 0);
     setcolor(0);
     fillellipse(65*pos+120, 65*(i-1)+90, 24, 24);
     StampaPedina(65*pos+120, 65*i+90, pl);
     delay(10);
  }
  top[pos]--;
  tavolo[top[pos]][pos] = pl;
}   /* end of InserisciPedina */

int ControllaVittoria(int pl)
{
  int ctrl;
  int i, j;

  for(j=0; j<6; j++)              /* controllo orizzontale */
   {
    ctrl = 0;
    for(i=0; i<7; i++)
     {
      if(tavolo[j][i] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

  for(i=0; i<7; i++)            /* controllo verticale */
   {
    ctrl = 0;
    for(j=0; j<6; j++)
     {
      if(tavolo[j][i] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

  for(j=0; j<3; j++) {            /* controllo diagonale 1 */
    ctrl = 0;
    for(i=0; i<7-j-1; i++) {
      if(tavolo[i+j][i] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

  for(j=0; j<3; j++)              /* controllo diagonale 2 */
   {
    ctrl = 0;
    for(i=1+j; i<7; i++)
     {
      if(tavolo[i-1-j][i] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

  for(j=0; j<3; j++)              /* controllo diagonale 3 */
   {
    ctrl = 0;
    for(i=0; i<6-j; i++)
     {
      if(tavolo[5-i][1+i+j] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

  for(j=0; j<3; j++)              /* controllo diagonale 4 */
   {
    ctrl = 0;
    for(i=0; i<6-j; i++)
     {
      if(tavolo[5-i-j][i] == pl)
	ctrl ++;
      else
	ctrl = 0;
      if(ctrl == 4)
	return(1);
     }
   }

   return(0);
}

void StampaVittoria(int pl)
{
  setcolor(1);
  bar3d(200, 200, 450, 230, 0, 0);
  settextjustify(CENTER_TEXT, CENTER_TEXT);
  if(pl == UOMO)
    outtextxy(325, 215, "Vince il giocatore VERDE");
  else
    outtextxy(325, 215, "Vince il computer");
}   /* end of StampaVittoria */

int TavoloPieno()
{
  int i, j;
  int ctrl;

  ctrl = 0;             /* controllo riempimento pedine */
  for(j=0; j<6; j++)
    for(i=0; i<7; i++)
      if(tavolo[j][i] != 0)
	ctrl ++;
  if(ctrl == 42)
     return(1);

  return(0);
}

void StampaMessaggioFinale()
{
    setcolor(1);
    setfillstyle(1, 14);
    bar3d(230, 200, 420, 230, 0, 0);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(325, 215, "Partita Terminata !!!");
}

void StampaPedina(int xp, int yp, int player)
 {
  if(player == UOMO)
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
 }   /* end of StampaPedina */

void InizializzaValori()
{
  int i, j;

  for(i=0; i<7; i++) top[i] = 6;
  
  for(i=0; i<6; i++)
    for(j=0; j<7; j++)
      tavolo[i][j] = 0;
}

int MossaComputer()
{
  int i, j;
  int mossefalse[7];
  int mossa;
  int ctrl;

  randomize();

  for(i=0; i<7; i++) {     /* controlla se c'Š la possibilit… di vincere */
       if(top[i] != 0) {
	   top[i]--;
	   tavolo[top[i]][i] = CPU;
	   if(ControllaVittoria(CPU)) {
	      tavolo[top[i]][i] = 0;
	      top[i]++;
	      return(i);
	   }
	   tavolo[top[i]][i] = 0;
	   top[i]++;
       }
  }

  for(i=0; i<7; i++) {     /* controlla se c'Š la possibili… di perdere */
      if(top[i] != 0) {
	  top[i]--;
	  tavolo[top[i]][i] = UOMO;
	  if(ControllaVittoria(UOMO)) {
	     tavolo[top[i]][i] = 0;
	     top[i]++;
	     return(i);
	  }
	  tavolo[top[i]][i] = 0;
	  top[i]++;
       }
  }

  for(i=0; i<7; i++)            /* controlla se una mossa del */
    if(top[i] != 0)             /* computer pu• causare la    */
       mossefalse[i] = 0;       /* vittoria del giocatore     */
    else
       mossefalse[i] = 1;
  for(i=0; i<7; i++) {
       if(top[i] != 0) {
	   top[i]--;
	   tavolo[top[i]][i] = CPU;
	   for(j=0; j<7; j++) {
		if(top[j] != 0) {
		    top[j]--;
		    tavolo[top[j]][j] = UOMO;
		    if(ControllaVittoria(UOMO))
		       mossefalse[i] = 1;
		    tavolo[top[j]][j] = 0;
		    top[j]++;
		}
	   }
	   tavolo[top[i]][i] = 0;
	   top[i]++;
       }
  }

  ctrl = 0;                    /* controlla se tutte le mosse sono false */
  for(i=0; i<7; i++)
    if(mossefalse[i] == 1) ctrl++;

  if(ctrl == 7)   /* se tutte le mosse sono false sceglie una mossa a caso */
     do {
	   mossa = rand() % 7;
	} while(top[mossa] == 0);
  else            /* altrimenti sceglie una mossa che non sia falsa */
     do {
	   mossa = rand() % 7;
	} while(mossefalse[mossa] == 1);

  return(mossa);
}    
