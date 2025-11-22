/* File : calendar.c
   Questo programma, dato in input l'anno, visualizza il calendario
   dell' anno inserito
*/

# include <stdio.h>
# include "simpio.h"
# include "genlib.h"

# define DOMENICA 0
# define LUNEDI 1
# define MARTEDI 2
# define MERCOLEDI 3
# define GIOVEDI 4
# define VENERDI 5
# define SABATO 6
                 
/* Prototipi di funzione */
void Istruzioni(void);
void StampaCalendario(int anno);
void StampaCalendarioMese(int mese, int anno);
string NomeMese(int anno);
int GiorniMese(int mese, int anno);
int PrimoGiornoMese(int mese, int anno);
void Indenta(int n);
int Anno_Bis(int anno);

main()
{
    int anno;

    Istruzioni();
    anno = GetInteger();
    StampaCalendario(anno);
}

/* Funzione : void Istruzioni()
 * Uso : Istruzioni();
 * Visualizza le istruzioni del programma
 */ 
void Istruzioni(void)
{
     printf("Il programma visualizza il calendario dell'anno inserito\n");
     printf("Inserisci l' anno che desideri visualizzare il calendario : ");
}

/* Funzione : void StampaCalendarioMese(int anno)
 * Uso : StampaCalendarioMese(anno);
 * Stampa il calendario dell'anno
 */
void StampaCalendario(int anno)
{
    int mese;

    for(mese=1; mese<=12; mese++) {
       StampaCalendarioMese(mese, anno);
       printf("\n");
       getchar();
    }
    return;
}

/* Funzione : void StampaCalendarioMese(int mese, int anno)
 * Uso : StampaCalendarioMese(mese, anno);
 * Stampa il calendario del mese appartenente all'anno indicatogli
 */
void StampaCalendarioMese(int mese, int anno)
{
    int n_giorni, giorno_sett, giorno, sett;

    printf("     %s  %d\n", NomeMese(mese), anno);
    printf(" Do Lu Ma Me Gi Ve Sa\n");

    n_giorni = GiorniMese(mese, anno);
    giorno_sett = PrimoGiornoMese(mese, anno);
    Indenta(giorno_sett);

    for(giorno=1; giorno<=n_giorni; giorno++) {
       printf(" %2d", giorno);
       if(giorno_sett == SABATO) printf("\n");
       giorno_sett = (giorno_sett + 1) % 7;
    }
    if(giorno_sett != DOMENICA) printf("\n");
}

/* Funzione : string NomeMese(int mese)
 * Uso : s = NomeMese(int mese);
 * Restituisce il nome del mese
 */
string NomeMese(int mese)
{
    switch(mese) {
	 case 1 : return("Gennaio");
	 case 2 : return("Febbraio");
	 case 3 : return("Marzo");
	 case 4 : return("Aprile");
	 case 5 : return("Maggio");
	 case 6 : return("Giugno");
	 case 7 : return("Luglio");
	 case 8 : return("Agosto");
	 case 9 : return("Settembre");
	 case 10 : return("Ottobre");
	 case 11 : return("Novembre");
	 case 12 : return("Dicembre");
    }
}

/* Funzione : int GiorniMese(int mese, int anno);
 * Uso : n = GiorniMese(mese, anno);
 * Restituisce il numero dei giorni del mese appartenente all'anno
 * indicatogli
 */
int GiorniMese(int mese, int anno)
{
    switch(mese) {
	 case 2 : if(Anno_Bis(anno))
	             return(29);
		  else
		     return(28);
	 case 4 : case 6 : case 9 : case 11 :
					      return(30);
	 default : return(31);
    }
}

/* Funzione : int Anno_Bis(int anno);
 * Uso : f = Anno_Bis(anno);
 * Restituisce valore vero se l'anno è bisestile altrimenti valore falso
 */
int Anno_Bis(int anno)
{
    return(((anno%4 == 0) && (anno%100 != 0)) || (anno%400 == 0));
}

/* Funzione : void Indenta(int n)
 * Uso : Indenta(n);
 * Sposta il cursre di n*3 posizioni per allinearlo sotto il giorno del mese
 */
void Indenta(int n)
{
   int i;
   for(i=0; i<n; i++) printf("   ");
}

/* Funzione : int PrimoGiornoMese(int mese, int anno)
 * Uso : PrimoGiornoMese(mese, anno);
 * Restituisce il primo giorno della settimana del mese e dell'anno
 * indicatogli
 */
int PrimoGiornoMese(int mese, int anno)
{
   int giorno_sett;
   int i;

   if(anno >= 1900) {
     giorno_sett = LUNEDI;
     for(i=1900; i<anno; i++) {
        giorno_sett = (giorno_sett + 365) % 7;
        if(Anno_Bis(i)) giorno_sett = (giorno_sett + 1) % 7;
     }
   } else {
     giorno_sett = LUNEDI;
     for(i=1900; i>=anno; i--) {
	giorno_sett = giorno_sett + (giorno_sett + (365%7)) % 7;
	if(Anno_Bis(i)) giorno_sett = (giorno_sett +(7-1)) % 7;
     }
   }

   for(i=1; i<mese; i++)
      giorno_sett = (giorno_sett + GiorniMese(i, anno)) % 7;
   
   return(giorno_sett);
}