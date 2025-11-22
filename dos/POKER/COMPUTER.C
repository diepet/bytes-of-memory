/*
 * File : COMPUTER.C
 * Questo file implementa l'interfaccia COMPUTER.H.
 */

#include <stdio.h>
#include <stdlib.h>
#include "computer.h"

/*
 * Funzione : DecidiApertura
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno, e del punteggio di Giocatore decide
 * l'apertura di un giocatore guidato dal computer.
 */

int DecidiApertura(Punteggio Giocatore, bool bluff)
{
   int scelta;

   randomize();
   scelta = rand() % 3;
   if(bluff) {
	if(scelta == 0) return(MAX_PUNTATA);
	if(scelta == 1) return(200);
	if(scelta == 2) return(150);
   }

   switch(Giocatore.punto) {
       case P_SCALAREALE   : return(MAX_PUNTATA);
       case P_COLORE       : return(MAX_PUNTATA);
       case P_POKER        : if(scelta == 0)  return(200);
			     else  return(MAX_PUNTATA);
       case P_FULL         : if(scelta == 0)  return(MAX_PUNTATA);
			     else if(scelta == 1)  return(200);
			     else if(scelta == 2)  return(150);
       case P_SCALA	   :
       case P_TRIS	   : if(scelta == 0) return(200);
			     else return(150);
       case P_DOPPIACOPPIA : if(scelta == 0) return(100);
			     else return(150);
       default       	   : if(scelta == 0) return(100);
			     else return(50);
   }
}

/*
 * Funzione : CambiaCarteComputer
 * La funzione a seconda delle carte di Giocatore decide quali cambiarne per
 * un giocatore guidato dal computer e ne restituisce il numero.
 * Nel caso in cui il computer ha un punteggio compreso tra la scala reale
 * e la doppia coppia allora il comportamento Š unico (ad esempio se il
 * computer ha una doppia coppia allora cambier… sempre una carta) mentre
 * in caso contrario (se ha una coppia o non ha nulla) la funzione
 * controlla anche se ha quattro quinti di colore, o quattro quinti di scala
 * per decidere come comportarsi.
 * Se decidiamo di bluffare allora la funzione cambia da 0 a 2 carte casuali.
 * Indichiamo le carte cambiate ponendo a 0 il loro campo valore.
 * NOTA : Le carte devono essere ordinate.
 */

int CambiaCarteComputer(Carta Giocatore[], bool bluff)
{
   Punteggio x;
   int scelta;
   int i;
   int val; /* contiene il valore della seconda coppia di una doppia coppia */
   int seme;
   int somma;


   if(bluff) {       /* se bluffa cambia le prime carte */
      randomize();
      scelta = rand() % 3;
      if(scelta == 0)    return(0);
      if(scelta == 1) {
	  Giocatore[0].valore = 0;
	  return(1);
      }
      if(scelta == 2) {
	  Giocatore[0].valore = 0;
	  Giocatore[1].valore = 0;
	  return(2);
      }
   }

   x = SommaPunti(Giocatore);
   switch(x.punto) {
      case P_SCALAREALE   : /* In questi casi non cambia nessuna carta */
      case P_COLORE       :
      case P_POKER        :
      case P_FULL         :
      case P_SCALA	  : return(0);

       case P_TRIS        : /* Modifica le carte dal valore diverso da */
			    /* quelle del tris.			       */
			    for(i=0; i<5; i++)
			      if(Giocatore[i].valore != x.massima.valore)
				 Giocatore[i].valore = 0;
			    return(2);

      case P_DOPPIACOPPIA : /* Dopo aver trovato il valore della seconda  */
			    /* coppia, cerca e modifica la carta con      */
			    /* valore diverso da quello delle due coppie. */
			    if(Giocatore[0].valore != Giocatore[1].valore)
			       val = Giocatore[1].valore;
			    else
			       val = Giocatore[0].valore;

			    for(i=0; i<5; i++) {
			      if((Giocatore[i].valore != x.massima.valore) &&
				 (Giocatore[i].valore != val))
				    Giocatore[i].valore = 0;
			    }
			    return(1);

	    case P_COPPIA : /* Se il computer ha quattro quinti di colore */
			    /* allora cambia la carta col seme diverso.   */
			    seme = QuattroQuintiColore(Giocatore);
			    if(seme != -1) {
			       for(i=0; i<5; i++) {
				 if(seme != Giocatore[i].seme)
				    Giocatore[i].valore = 0;
			       }
			       return(1);
			    }

			    /* Se ha quattro quinti di scala decide         */
			    /* casualmente se tentare la scala o conservare */
			    /* la coppia. Se tentiamo la scala la carta da  */
			    /* cambiare Š la succesiva a quella della carta */
			    /* massima.					    */
			    randomize();
			    scelta = rand() % 2;
			    if((scelta == 0) &&
			       QuattroQuintiScala(Giocatore)) {
			       for(i=0; i<4; i++) {
				  if((Giocatore[i].valore == x.massima.valore)
				     && (Giocatore[i].seme == x.massima.seme))
				       Giocatore[i+1].valore = 0;
			       }
			       return(1);
			    }

			    /* Cerca e modifica le carte diverse da quelle */
			    /* della coppia.				   */
			    for(i=0; i<5; i++)
			       if(Giocatore[i].valore != x.massima.valore)
				 Giocatore[i].valore = 0;
			    return(3);

		  default : /* Se il computer non ha nessuna combinazione */
			    /* verifica prima se ha quattro quinti di     */
			    /* colore, se s cambia la carta col seme     */
			    /* diverso.                                   */
			    seme = QuattroQuintiColore(Giocatore);
			    if(seme != -1) {
			       for(i=0; i<5; i++) {
				  if(seme != Giocatore[i].seme)
				      Giocatore[i].valore = 0;
			       }
			       return(1);
			    }

			    /* Se ha quattro quinti di scala la carta da */
			    /* cambiare per tentare la scala pu• essere  */
			    /* la prima o l'ultima.                      */
			    /* Se la somma delle differenze tra l'ultime */
			    /* 4 carte Š maggiore o uguale a 5 allora    */
			    /* bisogna cambiare l'ultima altrimenti la   */
			    /* prima.					 */
			    if(QuattroQuintiScala(Giocatore)) {
			       somma = 0;
			       for(i=1; i<4; i++) {
				   somma += Giocatore[i+1].valore -
					    Giocatore[i].valore;
			       }
			       if(somma >= 5)  Giocatore[4].valore = 0;
			       else Giocatore[0].valore = 0;
			       return(1);
			    }

			    /* Se non ha ne quattro quinti di scala, ne  */
			    /* quattro quinti di colore allora cambia le */
			    /* prime 4 carte.				 */
			    for(i=0; i<4; i++) Giocatore[i].valore = 0;
			    return(4);

   }
}

/*
 * Funzione : QuattroQuintiColore
 * La funzione verifica per ogni seme, se il giocatore guidato dal computer
 * ha quattro carte dello stesse seme. Se s restituisce il valore del seme
 * altrimenti restituisce -1.
 */

int QuattroQuintiColore(Carta Giocatore[])
{
  int i;
  int seme;
  int ctrl;

  for(seme=PICCHE; seme<=CUORI; seme++) {
     ctrl = 0;
     for(i=0; i<5; i++) {
	if(Giocatore[i].seme == seme)  ctrl++;
     }
     if(ctrl == 4)
	 return(seme);
  }

  return(-1);
}

/*
 * Funzione : QuattroQuintiScala
 * La funzione rileva se il giocatore guidato dal computer ha quattro
 * quinti di scala.
 * Per fare questo utilizza due metodi di rilevamento a seconda se il computer
 * ha una coppia o meno.
 * Se ha una coppia il computer ha quattro quinti di scala se la somma delle
 * differenze tra una carta e l'altra Š minore o uguale a 4.
 * Altrimenti se non ha una coppia il computer ha quattro quinti di scala se
 * la differenza tra la penultima e la prima carta oppure tra l'ultima e la
 * seconda Š minore o uguale a 4.
 */

bool QuattroQuintiScala(Carta Giocatore[])
{
  int i;
  int somma;
  Carta temp; /* contiene il valore dell'eventuale coppia */

  if(Coppia(Giocatore, &temp)) {
      somma = 0;
      for(i=0; i<4; i++) {
	 somma += (Giocatore[i+1].valore - Giocatore[i].valore);
      }
      return(somma <= 4);
  }

  return(((Giocatore[3].valore-Giocatore[0].valore) <= 4) ||
	 ((Giocatore[4].valore-Giocatore[1].valore) <= 4));
}

/*
 * Funzione : RilancioComputer
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno, e del punteggio di Giocatore decide
 * il rilancio di un giocatore guidato dal computer.
 */

int RilancioComputer(Punteggio Giocatore, bool bluff)
{
  int scelta;

  randomize();
  scelta = rand() % 3;
  if(bluff) {
	if(scelta == 0) return(MAX_PUNTATA);
	if(scelta == 1) return(200);
	if(scelta == 2) return(150);
  }

  switch(Giocatore.punto) {
       case P_SCALAREALE :
       case P_COLORE     :
       case P_POKER      : if(scelta == 0) return(MAX_PUNTATA);
			   else  return(200);
       case P_FULL       : if(scelta == 0) return(200);
			   else return(150);
       case P_SCALA      :
       case P_TRIS       : if(scelta == 0) return(100);
			   else return(150);
     case P_DOPPIACOPPIA : if(scelta == 0) return(100);
			   else return(50);
     default             : if(scelta == 0) return(100);
			   else return(50);
  }
}

/*
 * Funzione : DecisioneInizialeCpu
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno, e del punteggio di Giocatore decide
 * cosa propone inizialmente un giocatore guidato dal computer tra RILANCIO,
 * PAROLA e CHIP.
 */

Proposta DecisioneInizialeCpu(Punteggio Giocatore, bool bluff)
{
    int scelta;

    if(bluff)  return(RILANCIO);

    randomize();
    scelta = rand() % 3;

    switch(Giocatore.punto) {
       case P_COPPIA       : if(scelta == 0) return(CHIP);
			     if(scelta == 1) return(PAROLA);
			     if(scelta == 2) return(RILANCIO);
       case P_DOPPIACOPPIA : if(scelta == 0) return(CHIP);
			     else return(RILANCIO);
       default             : return(RILANCIO);
   }
}

/*
 * Funzione : DecisioneCpu
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno, del punteggio di Giocatore e della
 * quantit… di denaro nel piatto, decide come deve rispondere un giocatore
 * guidato dal computer tra RILANCIO, VEDO e PASSO.
 */

Proposta DecisioneCpu(Punteggio Giocatore, bool bluff, int piatto)
{
    int scelta;

    if(bluff)  return(RILANCIO);

    randomize();
    scelta = rand() % 3;

    switch(Giocatore.punto) {
       case P_NIENTE       : return(PASSO);
       case P_COPPIA       : if(piatto >= 550) {
				  if(scelta == 0) return(VEDO);
				  else return(PASSO);
			     } else {
				  if(scelta == 0) return(PASSO);
				  else return(VEDO);
			     }
       case P_DOPPIACOPPIA : if(piatto >= 550) {
				  if(scelta == 0) return(PASSO);
				  else return(VEDO);
			     } else return(VEDO);
       case P_TRIS         :
       case P_SCALA        : if(piatto >= 1500) {
				 if(scelta == 0) return(VEDO);
				 else return(RILANCIO);
			     } else {
				 if(scelta == 0) return(RILANCIO);
				 else return(VEDO);
			     }
       default             : if(piatto >= 2000) {
				  if(scelta == 0) return(RILANCIO);
				  else return(VEDO);
			     } else return(RILANCIO);
    }
}

/*
 * Funzione : RispondeParolaCpu
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno e del punteggio di Giocatore decide se
 * un giocatore guidato dal computer accetta la 'Parola' proposta da un
 * altro giocatore.
 */

bool RispondeParolaCpu(Punteggio Giocatore, bool bluff)
{
    int scelta;

    if(bluff) return(FALSE);

    randomize();
    scelta = rand() % 3;

    switch(Giocatore.punto) {
	       case P_COPPIA : if(Giocatore.massima.valore < JACK)
				   return(TRUE);
			       if(scelta == 0) return(FALSE);
			       else return(TRUE);
	 case P_DOPPIACOPPIA : if(scelta == 0) return(TRUE);
			       else return(FALSE);
    }

    return(FALSE);
}

/*
 * Funzione : RispondeParolaCpu
 * La funzione genera un numero casuale compreso tra 0 e 2. A seconda di
 * questo valore, se bluffa o meno e del punteggio di Giocatore decide se
 * un giocatore guidato dal computer accetta il 'Chip' proposta da un
 * altro giocatore.
 */

bool RispondeChipCpu(Punteggio Giocatore, bool bluff)
{
    int scelta;

    if(bluff) return(FALSE);

    randomize();
    scelta = rand() % 3;

    switch(Giocatore.punto) {
	       case P_COPPIA : if(Giocatore.massima.valore < JACK)
				   return(TRUE);
			       if(scelta == 0) return(FALSE);
			       else return(TRUE);
	 case P_DOPPIACOPPIA : if(scelta == 0) return(TRUE);
			       else return(FALSE);
    }

    return(FALSE);
}