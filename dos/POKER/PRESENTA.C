/*
 * File : PRESENTA.C
 * Questo file implementa l'interfaccia PRESENTA.H .
 */

#include <graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include "mazzo.h"
#include "presenta.h"

/*
 * Funzione : Presentazione
 * Dopo aver stampato il titolo principale, vengono fatti scorrere sullo
 * schermo i nomi degli autori del gioco. Per ottenere l'effetto dello
 * scorrimento il nome viene prima visualizzato sullo schermo, quindi
 * salviamo in memoria l'immagine della scritta, e la stampiamo pió volte
 * sullo schermo finchä non raggiunge la posizione desiderata.
 * Infine viene chiamata la funzione CarteSparse che visualizza delle carte
 * casuali sparse per tutto lo schermo.
 */

void Presentazione(void)
{
  int size, i;
  void *ptr;

  cleardevice();
  setbkcolor(1);
  setcolor(13);
  settextstyle(TRIPLEX_FONT, 0, 5);
  settextjustify(1, 1);
  outtextxy(320, 40, "CORSO DI");
  outtextxy(320, 90, "LABORATORIO DI INFORMATICA I");
  settextstyle(SMALL_FONT, 0, 5);
  outtextxy(320, 165, "Anno Accademico 1996/97" );
  settextjustify(2,0);
  outtextxy(620, 130, "prof. D. Parente" );

  setbkcolor(1);


  settextstyle(TRIPLEX_FONT, 0, 3);
  setcolor(10);
  settextjustify(2, 0);
  /* stampa il primo nome */
  outtextxy(638, 250, "FEDERICA ACIERNO");
  /* calcola la dimensione dell'immagine del nome */
  size = imagesize(420, 230, 639, 257);
  /* assegna a ptr uno spazio di memoria dalle dimensioni di size */
  ptr = (void *) malloc(size);
  /* salva l'immagine nel blocco di memoria puntato da ptr */
  getimage(420, 230, 639, 257, ptr);
  for(i=0; i<225; i++)
       putimage(420-i, 230, ptr, COPY_PUT);
  /* libera il blocco di memoria puntato da ptr */
  free(ptr);

  setcolor(14);
  settextjustify(0, 2);
  outtextxy(200, 440, "DIEGO PETTISANI");
  size = imagesize(200, 440, 400, 470);
  ptr = (void *) malloc(size);
  getimage(200, 440, 400, 470, ptr);
  for(i=0; i<183; i++)
       putimage(200, 440-i, ptr, COPY_PUT);
  free(ptr);

  setcolor(4);
  settextjustify(0, 2);
  outtextxy(2, 290, "FELICIA RAMUNDO");
  size = imagesize(0, 290, 202, 320);
  ptr = (void *) malloc(size);
  getimage(0, 290, 202, 320, ptr);
  for(i=0; i<199; i++)
       putimage(i, 290, ptr, COPY_PUT);
  free(ptr);

  setcolor(15);
  settextstyle(DEFAULT_FONT, 0, 0);
  setcolor(15);
  outtextxy(440, 245, "56 / 01140");
  outtextxy(440, 275, "56 / 100142");
  outtextxy(440, 305, "56 / 100008");

  settextstyle(SANS_SERIF_FONT, 0, 6);
  settextjustify(1, 1);

  outtextxy(320, 400, "P R E S E N T A N O");
  getch();
  CarteSparse();
}

/*
 * Funzione : CarteSparse
 * Visualizza delle carte casuali per tutto schermo.
 */

void CarteSparse(void)
{
  int i;
  int x, y;
  Carta s;

  randomize();
  for(i=0; i<80; i++) {
     s.seme = rand() % 4;
     s.valore = rand() % 8 + 7;
     x = rand() % 550;
     y = rand() % 400;
     setfillstyle(1, 0);
     bar(x, y, x+110, y+160);
     StampaCarta(x, y, s);
  }
}