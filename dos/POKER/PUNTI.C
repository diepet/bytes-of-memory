/*
 * File : PUNTI.C
 * Questo file implementa l'interfaccia PUNTI.H .
 */

#include <stdio.h>
#include "punti.h"

/*
 * Funzione : Coppia
 * Se la funzione individua due carte consecutive che hanno lo stesso
 * valore in Giocatore restituisce TRUE e la carta massima Š la prima della
 * coppia.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Coppia(Carta Giocatore[], Carta *max)
{
   int i;

   /* cerca una coppia */
   for(i=0; i<4; i++) {
      if(Giocatore[i].valore == Giocatore[i+1].valore) {
	*max = Giocatore[i];
	return(TRUE);
      }
   }

   return(FALSE);
}

/*
 * Funzione : DoppiaCoppia
 * La funzione verifica prima se c'Š una prima coppia, se trovata ricerca
 * una seconda coppia tra le carte restanti. La carta massima Š la prima
 * della seconda coppia (la coppia pi— grande).
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool DoppiaCoppia(Carta Giocatore[], Carta *max)
{
   int i, j;
   bool ctrl1 = FALSE, ctrl2 = FALSE; /* indicano la presenza delle coppie */

   /* cerca una prima coppia, se trovata il ciclo termina */
   for(i=0; i<4 && !ctrl1; i++) {
       if(Giocatore[i].valore == Giocatore[i+1].valore)
	  ctrl1 = TRUE;
   }

   /* cerca una seconda coppia tra le carte */
   /* restanti, se trovata il ciclo termina */
   for(j=i; j<4 && !ctrl2; j++) {
       if(Giocatore[j].valore == Giocatore[j+1].valore)
	  ctrl2 = TRUE;
   }

   if(ctrl1 && ctrl2) {
      *max = Giocatore[j-1];
      return(TRUE);
   }

   return(FALSE);
}

/*
 * Funzione : Tris
 * Se la funzione individua tre carte consecutive che hanno lo stesso
 * valore in Giocatore restituisce TRUE e la carta massima Š la prima del
 * tris.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Tris(Carta Giocatore[], Carta *max)
{
    int i;

    /* cerca un tris */
    for(i=0; i<3; i++) {
       if((Giocatore[i].valore == Giocatore[i+1].valore) &&
	  (Giocatore[i+1].valore == Giocatore[i+2].valore)) {
	      *max = Giocatore[i];
	      return(TRUE);
       }
    }

    return(FALSE);
}

/*
 * Funzione : Scala
 * La funzione controlla prima se le carte di Giocatore hanno la combinazione
 * 7 - 8 - 9 - 10 - ASSO (poichŠ Š una scala valida) e in questo caso
 * la carta massima sar… quella che contiene il valore 10 (poichŠ in questo
 * caso l'asso ha un valore inferiore al 7).
 * Se le carte non hanno questa combinazine la funzione controlla se ci sono
 * cinque carte scalari in ordine crescente, la carta massima sar…
 * l'ultima (la pi— grande).
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Scala(Carta Giocatore[], Carta *max)
{
    int i;
    int ctrl = 0;

    /* controlla se Giocatore ha la combinazione 7 - 8 - 9 - 10 - ASSO */
    if((Giocatore[0].valore == 7) && (Giocatore[1].valore == 8) &&
       (Giocatore[2].valore == 9) && (Giocatore[3].valore == 10) &&
       (Giocatore[4].valore == ASSO)) {
	   *max = Giocatore[3];
	   return(TRUE);
    }

    /* controlla se Giocatore ha cinque carte scalari in ordine crescente */
    for(i=0; i<4; i++) {
	 if(Giocatore[i].valore == Giocatore[i+1].valore - 1)
	     ctrl++;
    }
    if(ctrl == 4) {
	   *max = Giocatore[4];
	   return(TRUE);
    }

    return(FALSE);
}

/*
 * Funzione : Full
 * La funzione controlla prima se c'Š un tris tra le prime tre carte ed una
 * coppia tra le ultime due, poi se c'Š una coppia tra le prime due carte ed
 * un tris tra le ultime tre carte. La carta massima Š la prima del tris.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Full(Carta Giocatore[], Carta *max)
{
   /* se c'Š un tris tra le prime tre carte ed una coppia tra le ultime due */
   if((Giocatore[0].valore == Giocatore[1].valore) &&
      (Giocatore[1].valore == Giocatore[2].valore) &&
      (Giocatore[3].valore == Giocatore[4].valore)) {
	   *max = Giocatore[0];
	   return(TRUE);
    }

   /* se c'Š una coppia tra le prime due carte ed un tris tra le ultime tre */
    if((Giocatore[0].valore == Giocatore[1].valore) &&
       (Giocatore[2].valore == Giocatore[3].valore) &&
       (Giocatore[3].valore == Giocatore[4].valore)) {
	   *max = Giocatore[2];
	   return(TRUE);
    }

    return(FALSE);
}

/*
 * Funzione : Poker
 * Se la funzione individua quattro carte consecutive che hanno lo stesso
 * valore in Giocatore restituisce TRUE e la carta massima Š la prima del
 * poker.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Poker(Carta Giocatore[], Carta *max)
{
   int i;
   int ctrl = 0;

   /* cerca un poker */
   for(i=0; i<4 && ctrl < 3; i++) {
      if(Giocatore[i].valore == Giocatore[i+1].valore)
	ctrl ++;
   }

   if(ctrl == 3) {
	*max = Giocatore[i-2];
	return(TRUE);
   }

   return(FALSE);
}

/*
 * Funzione : Colore
 * La funzione controlla se le cinque carte di Giocatore hanno lo stesso
 * seme. In questo caso la carta massima Š l'ultima (la pi— grande).
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool Colore(Carta Giocatore[], Carta *max)
{
   int i;
   int ctrl = 0;

   /* controlla se le carte hanno lo stesso seme */
   for(i=0; i<4; i++) {
      if(Giocatore[i].seme == Giocatore[i+1].seme)
	ctrl ++;
   }

   if(ctrl == 4) {
	*max = Giocatore[4];
	return(TRUE);
   }

   return(FALSE);
}

/*
 * Funzione : ScalaReale
 * La funzione controlla se Giocatore ha un 'Colore' ed una 'Scala'.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

bool ScalaReale(Carta Giocatore[], Carta *max)
{
   return((Colore(Giocatore, max)) && (Scala(Giocatore, max)));
}

/*
 * Funzione : SommaPunti
 * La funzione controlla (partendo dalla combinazione pi— grande, cioŠ la
 * scala reale) quale punteggio ha Giocatore e lo restituisce.
 * NOTA : Le carte devono essere ordinate per valore (in modo crescente) e
 * per seme (in modo decrescente).
 */

Punteggio SommaPunti(Carta Giocatore[])
{
   Punteggio x;

   if(ScalaReale(Giocatore, &x.massima)) {
       x.punto = P_SCALAREALE;
       return(x);
   }
   if(Colore(Giocatore, &x.massima)) {
       x.punto = P_COLORE;
       return(x);
   }
   if(Poker(Giocatore, &x.massima)) {
       x.punto = P_POKER;
       return(x);
   }
   if(Full(Giocatore, &x.massima)) {
       x.punto = P_FULL;
       return(x);
   }
   if(Scala(Giocatore, &x.massima)) {
       x.punto = P_SCALA;
       return(x);
   }
   if(Tris(Giocatore, &x.massima)) {
       x.punto = P_TRIS;
       return(x);
   }
   if(DoppiaCoppia(Giocatore, &x.massima)) {
       x.punto = P_DOPPIACOPPIA;
       return(x);
   }
   if(Coppia(Giocatore, &x.massima)) {
       x.punto = P_COPPIA;
       return(x);
   }

   /* se non ha niente la carta massima Š l'ultima (la pi— grande) */
   x.massima = Giocatore[4];
   x.punto = P_NIENTE;
   return(x);
}

/*
 * Funzione : Vincitore
 * La funzione controlla se Giocatore1 ha un punteggio pi— grande di
 * Giocatore2. Per verificarlo controlla prima il valore della combinazione,
 * se Š uguale controlla il valore della carta massima, se Š uguale anche
 * questo controlla chi ha il seme pi— alto.
 */

bool Vincitore(Punteggio Giocatore1, Punteggio Giocatore2)
{
   /* se hanno la stessa combinazione */
   if(Giocatore1.punto == Giocatore2.punto) {
       /* se hanno la stessa combinazione e lo stesso valore della carta max */
       if(Giocatore1.massima.valore == Giocatore2.massima.valore) {
	  return(Giocatore1.massima.seme > Giocatore2.massima.seme);
       }
       return(Giocatore1.massima.valore > Giocatore2.massima.valore);
   }
   return(Giocatore1.punto > Giocatore2.punto);
}

/*
 * Funzione : PuoAprire
 * La funzione verifica se Giocatore pu• aprire controllando se ha una
 * coppia maggiore o uguale di min, oppure un punteggio maggiore della
 * coppia.
 */

bool PuoAprire(Punteggio Giocatore, int min)
{
  return(((Giocatore.punto == P_COPPIA) && (Giocatore.massima.valore >= min))
      || (Giocatore.punto > P_COPPIA));
}