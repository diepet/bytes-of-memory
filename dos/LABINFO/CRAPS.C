/* File : craps.c
 * Questo programma è una simulazione del gioco del craps.
 * Le regole del gioco consistono in un primo lancio dei due dadi, se in
 * questo primo lancio di dadi si ottiene 2, 3, o 12 allora subito si
 * perde; mentre se si ottiene 7 o 11 subito si vince; negli altri casi
 * si ripete il lancio dei dadi finchè non esce il primo punteggio
 * ottenuto (e si vince) o un 7 (e si perde)
 */

#include <stdio.h>
#include <stdlib.h>
#include "random2.h"
#include "genlib.h"
#include "simpio.h"

/* prototipi di funzione */
void Istruzioni();
int LanciaDadi();
bool PrimoControlloVittoria(int p);
bool PrimoControlloSconfitta(int p);
bool Controllo(int x, int p);
void StampaMessaggioFinale(int x, int p);
bool ControlloVittoria(int x, int p);

main()
{
   int primo;     /* primo punteggio ottenuto */
   int x;
   int soldi;
   int puntata;

   Istruzioni();

   srand((int) time(NULL));
   soldi = 1000;
   while(soldi > 0) {
       printf("Hai un totale di %d$\n", soldi);
       printf("Inserisci i soldi che vuoi puntare (-1 per uscire):");
       puntata = GetInteger();
       if(puntata == -1) break;
       soldi -= puntata;
       printf("Premi un tasto per lanciare i dadi\n\n");
       getch();
       primo = LanciaDadi();
       if(PrimoControlloVittoria(primo)) 
       {
	  printf("Hai ottenuto %d vinci al primo colpo\n\n", primo);
          soldi += (puntata * 2);
       }     
       else
       {
          if(PrimoControlloSconfitta(primo))
          {
              printf("Hai ottenuto %d perdi al primo colpo\n\n", primo);
          }
          else
          {  
	     printf("Hai ottenuto %d, adesso devi ottenere lo stesso punteggio per vincere\n\n", primo);
             x = 0;
	     while(!Controllo(x, primo))
	     {
	         printf("Premi un tasto per lanciare i dadi\n\n");
	         getch();
	         x = LanciaDadi();
	         printf("Hai ottenuto %d\n\n", x);
	     }
	     StampaMessaggioFinale(x, primo);
	     if(ControlloVittoria(x, primo)) {
		soldi += (puntata * 2);
             }
	  } 
       }
   }                        
   if(soldi <= 0) 
      printf("Hai perso tutto!!!");
   
}

/* Funzione : void Istruzioni()
 * Uso : Istruzioni();
 * Stampa le istruzioni del gioco sullo schermo
 */
void Istruzioni()
{
   printf("CRAPS\n\n");
   printf("Le regole del gioco consistono in un primo lancio dei due dadi,\n");
   printf("se in questo primo lancio di dadi si ottiene 2, 3, o 12 allora \n");
   printf("subito si perde; mentre se si ottiene 7 o 11 subito si vince; \n");
   printf("negli altri casi si ripete il lancio dei dadi finchè non esce \n");
   printf("il primo punteggio ottenuto (e si vince) o un 7 (e si perde)\n\n");
}

/* Funzione : int LanciaDado()
 * Uso : d = LanciaDado();
 * Restituisce un numero casuale compreso tra 1 e 12 per simulare il
 * lancio di due dadi
 */
int LanciaDadi()
{
   return(RandomInteger(1, 6) + RandomInteger(1, 6));
}

/* Funzione : bool PrimoControlloVittoria(int p)
 * Uso : if(PrimoControlloVittoria(p)) ...
 * Restituisce valore vero se il punteggio p è uguale a 7 o a 11
 */
bool PrimoControlloVittoria(int p)
{
   return((p == 7) || (p == 11));
}

/* Funzione : bool PrimoControlloSconfitta(int p)
 * Uso : if(PrimoControlloVittoria(p)) ...
 * Restituisce valore vero se il punteggio p è uguale a 2, 3 o a 12
 */
bool PrimoControlloSconfitta(int p)
{
   return((p == 2) || (p == 3) || (p == 12));
}


/* Funzione : bool Controllo(int x, int p)
 * Uso : if(Controllo(x, p)) ...
 * Restituisce valore vero se il punteggio p è uguale a x o 7, cioè se si
 * vince o se si perde
 */
bool Controllo(int x, int p)
{
   return((x == p) || (x == 7));
}


/* Funzione : void StampaMessaggioFinale(int x, int p)
 * Uso : StampaMessaggioFinale(x, p);
 * Visualizza un messaggio verificando se x è uguale a p o uguale a 7
 */
void StampaMessaggioFinale(int x, int p)
{
   if(x == p) {
      printf("Complimenti! Hai vinto ottenendo %d\n\n", x);
   } else {
       if(x == 7) {
	   printf("Hai ottenuto 7! Hai perso!!!\n\n");
       }
   }
}

/* Funzione : bool ControlloVittoria(int x, int p)
 * Uso : if(ControlloVittoria(p)) ...
 * Restituisce valore vero abbiamo vinto
 */
bool ControlloVittoria(int x, int p)
{
   return(x == p);
}
