#include <stdio.h>
#include <conio.h>
#include "random.h"
#include "simpio.h"

string NomeMese(int anno);

main()
{
   int mesi[12], giorni[31];
   int n_persone;
   int tot_persone_vincenti;
   int i;

   for(i=0; i<12; i++) mesi[i] = 0;     /* azzeramento dei vettori */
   for(i=0; i<31; i++) giorni[i] = 0;

   printf("MONTE CARLO\n\n");
   printf("Inserisci il numero delle persone che giocano : ");
   n_persone = GetInteger();
   printf("\n");

   for(i=0; i<n_persone; i++) {
      mesi[RandomInteger(1, 12)]++;
   }

   tot_persone_vincenti = 0;
   for(i=0; i<12; i++) {
	 printf("Persone nate nel mese di %s : %d\n", NomeMese(i+1), mesi[i]);

	 if(mesi[i] >= 2) {
	     tot_persone_vincenti += mesi[i];
	 }
   }
                                                                                                                                                                                                                                                                                                     
   chance = 1;
   while((tot_persone_vincenti / chance) > 0.5)
     chance ++;
                     
}

/* Funzione : string NomeMese(int mese)
 * Uso : s = NomeMese(int mese);
 * Restituisce il nome del mese
 */
string NomeMese(int mese)
{
    switch(mese) {
	 case 1 : return("gennaio");
	 case 2 : return("febbraio");
	 case 3 : return("marzo");
	 case 4 : return("aprile");
	 case 5 : return("maggio");
	 case 6 : return("giugno");
	 case 7 : return("luglio");
	 case 8 : return("agosto");
	 case 9 : return("settembre");
	 case 10 : return("ottobre");
	 case 11 : return("novembre");
	 case 12 : return("dicembre");
    }
}