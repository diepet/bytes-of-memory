/*
 * File : INPUT.C
 * Questo file implementa l'interfaccia INPUT.H
 */

#include <graphics.h>
#include <string.h>
#include <conio.h>
#include <stdio.h>
#include "input.h"

/*
 * Funzione : InserisciNome
 * Per inserire la stringa di n caratteri la funzione utilizza un indice
 * 'pos' che controlla in che posizione dell'array inserire il carattere
 * battuto da tastiera e che non inseriamo una stringa maggiore di n
 * caratteri. Ogni volta che battiamo un carattere l' intera stringa viene
 * convertita in maiuscolo e visualizzata alla posizione x, y.
 * Per cancellare un carattere battuto disegniamo un quadrato vuoto dove
 * si trova la lettera e decrementiamo l'indice pos.
 * Se viene premuto INVIO restituisce TRUE (stringa inserita).
 * Se viene premuto ESC restituisce FALSE (stringa non pi— inserita).
 */

bool InserisciNome(int x, int y, char string[], int n)
{
   char ch;
   int pos = 0; /*   indice array */

   settextjustify(0, 2);
   settextstyle(DEFAULT_FONT, 0, 2);
   setfillstyle(1, 7);
   while(TRUE) {
      ch = getch();
	  switch(ch) {

	  case INVIO     : return(TRUE);
	  case ESC       : return(FALSE);
	  case BACKSPACE : if(pos != 0) {
			      pos--;
			      /* per cancellare il carattere dalla stringa */
			      string[pos] = '\0';
			      /* cancella il carattere sullo schermo */
			      bar(x + (pos * 16), y,
				  x + (pos * 16) + 15, y + 15);
			   }
			   break;
	  default        : if(ch >= 'A' && ch <= 'z') {
			       if(pos < n){
				    string[pos] = ch;
				    pos++;
				    /* in modo che string sia finita */
				    string[pos] = '\0';
				    strupr(string);
				    outtextxy(x, y, string);
			       }
			   }
      }
   }
}

/*
 * Funzione : InserisciNumero
 * L'inserimento del numero avviene scegliendolo con le freccie direzionali.
 * Il numero viene visualizzato alla posizione x, y e viene incrementato o
 * decrementato del valore di passo durante la scelta.
 * Per visualizzare il numero sullo schermo in modalit… grafica bisogna
 * convertire la variabile intera in una stringa di caratteri e quindi
 * utilizzare la funzione outtextxy che visualizza appunto una stringa
 * in modalit… grafica.
 */

int InserisciNumero(int x, int y, int min, int max, int passo)
{
   char strnum[10]; /* stringa che contiene il numero */
   int num = min;   /* numero da inserire */
   char ch;

   settextjustify(1, 1);
   settextstyle(DEFAULT_FONT, 0, 2);
   setfillstyle(1, 7);

   sprintf(strnum, "%d", num); /* converte l'intero in una stringa */
   while(TRUE) {
      /* cancella il numero precedente */
      bar(x - textwidth(strnum) / 2, y - textheight(strnum) / 2,
	  x + textwidth(strnum) / 2, y + textheight(strnum) / 2);
      sprintf(strnum, "%d", num); /* converte l'intero in una stringa */
      outtextxy(x, y, strnum);
      ch = getch();
      switch(ch) {
	  case INVIO     : return(num);
	  case ESC       : return(0);
	  case LEFT      : num -= passo;
			   if(num < min) num = max;
			   break;
	  case RIGHT     : num += passo;
			   if(num > max) num = min;
      }
   }
}

/*
 * Funzione : PremiTasto
 * Il ciclo while viene interotto solo se battiamo un carattere compreso
 * tra inf e sup, quindi il carattere viene restituito.
 */

char PremiTasto(char inf, char sup)
{
    char ch;

    while(TRUE) {
       ch = getch();
       if(ch >= inf && ch <= sup) break;
    }
    return(ch);
}