/*
 * File : GRAFICA.C
 * Questo file implementa l'interfaccia GRAFICA.H .
 */

#include <dos.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <graphics.h>
#include "carte.h"
#include "punti.h"
#include "grafica.h"

/*
 * Funzione : Istruzioni
 * La funzione dopo aver aperto il file REGOLE.TXT memorizza in string un
 * intero rigo del file (per indicare la fine della stringa quando legge
 * il carattere di new line '\n' dal file lo sostituisce nella stringa con
 * '\0') e lo visualizza sullo schermo in modalit… grafica. Quindi continua
 * il procedimento per gli altri righi dell'intero file.
 */

void Istruzioni(void)
{
    FILE *fp;
    char string[90];
    char ch;
    int i = 0;
    int y = 20; /* coordinata y delle righe sullo schermo */

    settextstyle(DEFAULT_FONT, 0, 0);
    settextjustify(0, 2);
    setcolor(15);
    cleardevice();
    fp = fopen("REGOLE.TXT", "r");
    if(fp == NULL) {
	 outtextxy(5, 5, "Errore apertura file : REGOLE:TXT");
    } else {
       while(!feof(fp)) {
	  ch = fgetc(fp);
	  string[i++] = ch;
	  if(ch == '\n') {
	     string[i-1] = '\0';
	     outtextxy(5, y, string);
	     y += 9;
	     i = 0;
	  }
       }
    }
    getch();
    fclose(fp);
}

/*
 * Funzione : StampaTavolo
 * Visualizza prima il tavolo da gioco e poi le carte coperte dei giocatori.
 */

void StampaTavolo(void)
{
    int i;

    cleardevice();
    setbkcolor(12);
    setcolor(12);
    line(0, 300, 300, 180);
    line(300, 180, 639, 180);
    setfillstyle(1, 2);
    floodfill(301, 181, 12);
    for(i=0; i<5; i++)  {
	StampaCartaCopertaUomo(20 + (120 * i) , 315);
	delay(25);
	StampaCartaCopertaCpu(318 + (i * 65), 186);
	delay(25);
    }
}

/*
 * Funzione : StampaTavolo
 * Visualizza il sacco al centro del tavolo.
 */

void StampaSacco(void)
{
    setcolor(12);
    arc(305, 259, 10, 200, 3);
    arc(310, 259, 170,10,2);
    ellipse(317, 259, 0, 170, 5, 3);
    ellipse(326, 260, 180, 0, 4, 2);
    arc(333, 259, 350, 180, 3);
    line(301 , 259, 312, 270);
    ellipse(312, 282,90,270,10,12);
    line(312, 294, 330, 294);
    ellipse(330, 282, 270, 90, 10, 12);
    line(330, 270, 336, 260);
    setfillstyle(1, 6);
    floodfill(320, 282, 12);
    settextstyle(TRIPLEX_FONT, 0, 2);
    settextjustify(1, 1);
    outtextxy(320, 278,"$");
}

/*
 * Funzione : StampaInfoGiocatori
 * Visualizza i nomi e i soldi dei giocatori, e i soldi nel piatto.
 */

void StampaInfoGiocatori(char nome[], int soldi_uomo, int soldi_cpu, int piatto)
{
    char string[20];

    setfillstyle(1, 0);
    bar(0, 0, 639, 60);

    setcolor(4);
    settextjustify(0, 2);
    settextstyle(TRIPLEX_FONT, 0, 2);
    outtextxy(5, 5, nome);
    /* disegna una linea dalla lunghezza di nome */
    line(5, 28, 5 + textwidth(nome), 28);
    sprintf(string, "Soldi : %d $", soldi_uomo);
    outtextxy(5, 30, string);

    setcolor(9);
    settextjustify(2, 2);
    settextstyle(TRIPLEX_FONT, 0, 2);
    outtextxy(624, 5, "COMPUTER");
    line(516, 28, 626, 28);
    sprintf(string, "Soldi : %d $", soldi_cpu);
    outtextxy(624, 30, string);

    setcolor(10);
    settextjustify(1, 2);
    settextstyle(TRIPLEX_FONT, 0, 2);
    outtextxy(320, 5, "PIATTO");
    line(285, 28, 355, 28);
    sprintf(string, "%d $", piatto);
    outtextxy(320, 30, string);
}

/*
 * Funzione : StampaInfoGiocatori
 * Dopo aver disegnato una finestra, viene visualizzato il messaggio msg
 * esattamente al centro della finestra.
 */

void StampaMessaggio(char msg[])
{
   setcolor(15);                 /* disegna un primo rettangolo colorato */
   rectangle(135, 70, 505, 130);
   setfillstyle(1, 8);
   bar(136, 71, 504, 129);

   rectangle(140, 75, 500, 125); /* disegna un secondo rettangolo colorato */
   setfillstyle(1, 7);           /* pi— piccolo all'interno del primo.     */
   bar(141, 76, 499, 124);

   setcolor(12);                 /* stampa msg al centro della finestra */
   settextstyle(DEFAULT_FONT, 0, 0);
   settextjustify(1, 1);
   outtextxy(320, 100, msg);
}

/*
 * Funzione : StampaFinestraInput
 * Dopo aver stampato una finestrina, vengono disegnate due freccine al suo
 * interno che indicano i tasti da premere per scegliere il rilancio.
 */

void StampaFinestraInput(void)
{
   setcolor(15);                  /* disegna un primo rettangolo colorato */
   rectangle(270, 135, 370, 175);
   setfillstyle(1, 8);
   floodfill(271, 136, 15);

   rectangle(274, 139, 366, 171); /* disegna un secondo rettangolo colorato */
   setfillstyle(1, 7);            /* all'interno del primo.                 */
   bar(275, 140, 365, 170);

   setcolor(1);                   /* freccia a sinistra */
   line(280, 155, 285, 150);
   line(280, 155, 285, 160);
   line(285, 160, 285, 150);
   line(285, 153, 290, 153);
   line(285, 157, 290, 157);
   line(290, 153, 290, 157);
   setfillstyle(1, 1);
   floodfill(281, 155, 1);
   floodfill(289, 154, 1);

   line(360, 155, 355, 150);      /* freccia a destra */
   line(360, 155, 355, 160);
   line(355, 160, 355, 150);
   line(355, 153, 350, 153);
   line(355, 157, 350, 157);
   line(350, 153, 350, 157);
   floodfill(359, 155, 1);
   floodfill(351, 154, 1);
}

/*
 * Funzione : CancellaFinestraInput
 * Cancella la finestra di input disegnandogli sopra un rettangolo nero.
 */

void CancellaFinestraInput(void)
{
   setfillstyle(1, 12);
   bar(270, 135, 370, 175);
}

/*
 * Funzione : StampaSoldi
 * La funzione mostra n monetine che cadono dall'alto ed entrano nel sacco.
 * Per l'effetto della caduta memorizziamo l'immagine dello sfondo in cui
 * cade la monetina, quindi in un ciclo prima visualizziamo la monetina
 * (sempre pi— in basso) poi ridisegnamo lo sfondo.
 */

void StampaSoldi(int n)
{
   int i, j;
   void *ptr;
   int size;

   setcolor(12);
   settextstyle(TRIPLEX_FONT, 0, 1);
   settextjustify(1, 1);

   /* calcola la dimensione dell'immagine da memorizzare */
   size = imagesize(309, 0, 331, 280);
   /* assegna a ptr un blocco di memoria dalle dimensioni di size */
   ptr = (void *) malloc(size);
   /* memorizza lo sfondo in cui cade la moneta nella zona di memoria */
   /* puntata da ptr.						      */
   getimage(309, 0, 331, 280, ptr);
   for(j=0; j<n; j++) {
       for(i=0; i<17; i++) {
	    setfillstyle(1, 12);   /* disegna la moneta */
	    fillellipse(320, 2 + (i * 15), 10, 10);
	    setfillstyle(1, 14);
	    fillellipse(320, 5 + (i * 15), 10, 10);
	    outtextxy(320, 2 + (i * 15), "$");

	    delay(10);
	    putimage(309, 0, ptr, COPY_PUT); /* cancella la moneta */
       }
       sound(3000);
       delay(100);
       nosound();
   }
   free(ptr);  /* libera il blocco di memoria contente l'immagine */
}

/*
 * Funzione : StampaMenu
 * Stampa il men— principale del programma.
 */

void StampaMenu(void)
{
   int i;

   cleardevice();          /* pulisce lo schermo */
   setbkcolor(1);

   setcolor(12);	   /* rettangolo scritta poker */
   rectangle(80, 90, 560, 200);
   setfillstyle(1, 4);
   floodfill(81, 91, 12);

   settextjustify(1, 1);
   settextstyle(GOTHIC_FONT, 0, 9);
   setcolor(14);
   outtextxy(320, 120, "P o k e r");

   settextstyle(DEFAULT_FONT, 0, 0);
   setcolor(15);
   settextjustify(2, 2);
   outtextxy(560, 210, "Versione  1.0");

   setcolor(12);           /* rettangolo grande scritte menu */
   rectangle(95, 240, 545, 460);
   setfillstyle(1, 2);
   floodfill(96, 241, 12);

   for(i=0; i<4; i++) {    /* rettangoli scritte menu */
      setfillstyle(1, 12);
      bar(109, 259 + (i * 50), 539, 299 + (i * 50));
      setcolor(4);
      rectangle(105, 255 + (i * 50), 535, 295 + (i * 50));
      setfillstyle(1, 15);
      floodfill(106, 256 + (i * 50), 4);
   }

   setcolor(12);
   settextjustify(0, 2);
   settextstyle(TRIPLEX_FONT, 0, 4);
   outtextxy(110, 255, "1. Inizia Partita");
   outtextxy(110, 305, "2. Regole Gioco");
   outtextxy(110, 355, "3. Rivedi Presentazione");
   outtextxy(110, 405, "4. Uscita al DOS");
}

/*
 * Funzione : StampaFinestra
 * Disegna prima una finestra e poi un messaggio all'interno della finestra
 * che chiede di inserire il proprio nome.
 */

void StampaFinestra(void)
{
   setcolor(12);                  /* finestra */
   rectangle(95, 240, 545, 460);
   setfillstyle(1, 7);
   bar(96, 241, 544, 459);

   settextstyle(TRIPLEX_FONT, 0, 2);  /* scritte interne alla finestra */
   settextjustify(0, 2);
   outtextxy(130, 260, "Inserisci nome : ");
   settextstyle(DEFAULT_FONT, 0, 0);
   outtextxy(315, 272, "(Max 15 lettere)");
   outtextxy(130, 320, "_______________________________");
}

/*
 * Funzione : StampaMessaggioFinestra
 * Visualizza all'interno della finestra di StampaFinestra un messaggio
 * che chiede di inserire con quanti dollari iniziare la partita.
 */

void StampaMessaggioFinestra(void)
{
   settextstyle(TRIPLEX_FONT, 0, 2);
   settextjustify(0, 2);
   outtextxy(130, 360, "Quanti dollari vuoi cambiare ?");
   settextstyle(DEFAULT_FONT, 0, 0);
   outtextxy(130, 387, "(Usa le frecce per selezionare la quota)");
   outtextxy(130, 420, "________");
}

/*
 * Funzione : StampaMessaggioSconfitta
 * Dopo aver coperto lo schermo con delle carte sparse viene visualizzato
 * il messaggio di sconfitta.
 */

void StampaMessaggioSconfitta(void)
{
   CarteSparse();
   setcolor(12);
   settextstyle(TRIPLEX_FONT, 0, 6);
   settextjustify(1, 1);
   outtextxy(320, 240, "Hai perso !!!");
   getch();
}

/*
 * Funzione : StampaMessaggioVittoria
 * Dopo aver coperto lo schermo con delle carte sparse viene visualizzato
 * il messaggio di vittoria.
 */

void StampaMessaggioVittoria(void)
{
   CarteSparse();
   setcolor(4);
   settextstyle(TRIPLEX_FONT, 0, 6);
   settextjustify(1, 1);
   outtextxy(320, 240, "Hai vinto !!!");
   getch();
}

/*
 * Funzione : CambiaCarte
 * Per cambiare le carte utilizziamo un vettore di 5 valori booleani che ci
 * indica quali carte devono essere cambiate e quali no. Le carte da cambiare
 * vengono scelte utilizzando i tasti da 1 a 5 e vengono visualizzate sullo
 * schermo coperte. Al termine della scelta (quando premiamo INVIO) viene
 * posto a 0 il campo valore di tutte le carte che vogliamo cambiare e
 * viene restituito il numero di carte cambiate.
 */

int CambiaCarte(Carta Giocatore[])
{
     char ch;
     bool cambia[5]; /* indica quali carte vanno cambiate */
     int i, ctrl;

     /* inizializza i valori di cambia a FALSE */
     for(i=0; i<5; i++) cambia[i] = FALSE;

     while(ch != 13) {   /* finchŠ non premiamo INVIO */
	    ch = getch();
	    if(ch >= '1' && ch <= '5') {
		 /* dobbiamo sottrarre il valore ASCII di ch con il valore */
		 /* ASCII di '1' (che Š uguale a 49) per ottenere l'indice */
		 /* esatto del vettore cambia e per stampare le carte      */
		 /* nella giusta posizione.				   */
		 ch = ch - '1';
		 if(cambia[ch] == FALSE) {
		      cambia[ch] = TRUE;

		      /* controlla quante carte da cambiare */
		      /* sono state selezionate.	    */
		      ctrl = 0;
		      for(i=0; i<5; i++) {
			  if (cambia[i] == TRUE)  ctrl++;
		      }

		      /* se sono state selezionate 5 carte non fa niente */
		      /* (ripristina il valore precente di cambia[ch])   */
		      if(ctrl == 5) {
			  cambia[ch] = FALSE;
		      } else {
			 setfillstyle(1, 2);
			 bar(20 + (120 * ch) , 315, 131 + (120 * ch), 476);
			 StampaCartaCopertaUomo(20 + (120 * ch) , 315);
		      }
		 } else {
		      /* la carta viene rivisualizzata */
		      cambia[ch] = FALSE;
		      StampaCarta(20 + (120 * ch) , 315, Giocatore[ch]);
		 }

	    }
      }

      /* calcola quante carte sono state cambiate e modifica il campo */
      /* valore delle carte da cambiare ponendolo a 0.		      */
      ctrl = 0;
      for(i=0; i<5; i++) {
	     if(cambia[i] == TRUE) {
		 Giocatore[i].valore = 0;
		 ctrl++;
	     }
      }

      return(ctrl);
}
