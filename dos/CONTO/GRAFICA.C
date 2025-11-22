/*
 * File : GRAFICA.C
 * Questo file contiene l'implementazioni delle funzioni grafiche dichiarate
 * in GRAFICA.H
 */

#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include "grafica.h"

/*
 * Funzione : InizializzaGrafica
 * La funzione cerca prima di inizializzare la grafica cercando il file
 * EGAVGA.BGI, quindi verifica se non l'ha trovato con la funzione
 * graphresult. Se questa funzione verifica effetivamente che il file
 * non si trova nella directory del programma, allora ne esce con un
 * messaggio d'errore.
 * La modalit… grafica Š 640*480 pixel e 16 colori.
 */

void InizializzaGrafica(void)
{
   int gdriver = VGA, gmode = 2, errorcode;

   initgraph(&gdriver, &gmode, "");

   errorcode = graphresult();
   if (errorcode != grOk) {
      printf("Graphics error: %s\n", grapherrormsg(errorcode));
      printf("Press any key to halt:");
      getch();
      exit(1);
   }
}

/*
 * Funzione : StampaMenu
 * La funzione stampa il menu principale del programma.
 */

void Menu(void)
{
   cleardevice();

   setfillstyle(1, 1);   /* sfondo iniziale */
   floodfill(1, 1, 1);

   Titolo("BENVENUTI NELLA NOSTRA BANCA !!!");

   settextstyle(SANS_SERIF_FONT, 0, 2);
   setcolor(14);
   outtextxy(80, 160, "Si prega di selezionare l'operazione desiderata");

   setfillstyle(1, 0);        /* barre dell'opzioni */
   bar(105, 215, 545, 255);
   bar(105, 265, 545, 305);
   bar(105, 315, 545, 355);
   bar(105, 365, 545, 405);
   bar(105, 415, 545, 455);
   setfillstyle(1, 15);
   bar(100, 210, 540, 250);
   bar(100, 260, 540, 300);
   bar(100, 310, 540, 350);
   bar(100, 360, 540, 400);
   bar(100, 410, 540, 450);

   setcolor(0);              /* scritte nelle barre */
   settextstyle(TRIPLEX_FONT, 0, 4);
   outtextxy(105, 210, "1. Apertura nuovo conto");
   outtextxy(105, 260, "2. Deposito");
   outtextxy(105, 310, "3. Prelievo");
   outtextxy(105, 360, "4. Estratto Conto");
   outtextxy(105, 410, "5. Esci\n");
}

/*
 * Funzione : InserisciSoldi
 * La funzione stampa una scritta e poi una finestrina, quindi il valore
 * battuto dall'utente verr… restituito.
 */

long InserisciSoldi(void)
{
   long soldi;
   char buffer[30];

   setcolor(15);
   outtextxy(20, 148, "Soldi ==> ");
   Finestrina(13, 10, 10);
   soldi = atol(gets(buffer));
   return soldi;
}

/*
 * Funzione : Titolo
 * La funzione prima disegna un quadrato in alto sullo schermo, quindi
 * stampa al centro del quadrato la scritta contenuta in str.
 */

void Titolo(char *str)
{
   setcolor(2);          /* rettangolo di sopra */
   rectangle(20, 52, 620, 110);
   setfillstyle(1, 4);
   bar(21, 53, 619, 109);

   settextjustify(CENTER_TEXT, CENTER_TEXT);
   settextstyle(SANS_SERIF_FONT, 0, 4);  /* titolo */
   setcolor(2);
   outtextxy(320, 76, str);
   settextjustify(LEFT_TEXT, TOP_TEXT);
}

/*
 * Funzione : Finestrina
 * La funzione stampa una finestrina nera usata per inserire i vari dati
 * del programma. La finestrina viene stampata in posizione x,y ed Š grande
 * numcar caratteri.
 */

void Finestrina(int x, int y, int numcar)
{
   int i;

   gotoxy(x, y);
   for(i=0; i<numcar; i++)  printf(" ");
   gotoxy(x, y);
}

/*
 * Funzione : StampaScheda
 * La funzione stampa la scheda in cui vengono inseriti i dati del cliente.
 * Prima viene stampato il nome del campo dati, quindi a fianco una
 * finestrina nera la cui grandezza varia a seconda del numero massimo di
 * caratteri che si devono inserire del campo.
 */

void StampaScheda(void)
{
  settextstyle(DEFAULT_FONT, 0, 0);
  setcolor(15);
  outtextxy(20, 212, "Cognome : ");
  Finestrina(14, 14, 20);
  outtextxy(285, 212, "Nome : ");
  Finestrina(44, 14, 20);
  outtextxy(20, 244, "Indirizzo : ");
  Finestrina(16, 16, 20);
  outtextxy(300, 244, "Citta : ");
  Finestrina(47, 16, 20);
  outtextxy(550, 244, "Pr : ");
  Finestrina(75, 16, 2);
  outtextxy(20, 276, "Data Nascita : ");
  Finestrina(18, 18, 8);
  outtextxy(215, 276, "Numero Telefonico : ");
  Finestrina(48, 18, 15);
  outtextxy(20, 308, "Password : ");
  Finestrina(15, 20, 11);
}