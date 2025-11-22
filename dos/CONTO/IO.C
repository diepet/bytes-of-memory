/*
 * File : IO.C
 * Questo file contiene l'implementazioni delle funzioni di input/output
 * dichiarate in IO.H
 */

#include <stdio.h>
#include <conio.h>
#include <dos.h>

#include "conto.h"

/*
 * Funzione : GetPassword
 * La funzione scrive nella stringa codice la sequenza di tasti battuta
 * dall'utente. Ad ogni tasto che viene battuto viene stampato un *.
 * La funzione mette sempre in coda alla stringa codice il carattere '\0'
 * poiche questo Š il carattere che ci indica la fine della stringa.
 * La funzione si interrompe quando viene premuto il tasto INVIO.
 */

void GetPassword(char *codice)
{
    int pos = 0;
    char ch;

    codice[pos] = '\0';
    while(1) {
       ch = getch();
       if(ch == 13) break;   /* tasto INVIO */
       printf("*");
       codice[pos] = ch;
       codice[pos+1] = '\0';
       pos++;
    }
}

/*
 * Funzione : Inserisci_dati
 * La funzione mette in coda al file CONTO.MIO il record dati.
 * Il file viene aperto in modalit… append, se il file non esiste viene
 * aperto in modalit… scrittura creando uno nuovo.
 */

void Inserisci_dati(Dati_Persona dati)
{
  FILE *fd;
  if((fd = fopen("CONTO.MIO", "ab"))==NULL)
	 fd = fopen("CONTO.MIO", "wb");
  fwrite(&dati, sizeof(Dati_Persona), 1, fd);
  fclose(fd);
}
/*
 * Funzione : LeggiRecord
 * Uso : dato = LeggiRecord(pos, fp);
 * La funzione restituisce il record letto in posizione pos nel file
 * puntato da fp.
 */

Dati_Persona LeggiRecord(long pos, FILE *fp)
{
   Dati_Persona dp;
   fseek(fp, pos*sizeof(Dati_Persona), 0);
   fread(&dp, sizeof(Dati_Persona), 1, fp);
   return dp;
}

/*
 * Funzione : ScriviRecord
 * Uso : dato = ScriviRecord(pos, fp);
 * La funzione scrive il record dp in posizione pos nel file puntato da fp.
 */


void ScriviRecord(Dati_Persona dp, long pos, FILE *fp)
{
   fseek(fp, pos*sizeof(Dati_Persona), 0);
   fwrite(&dp, sizeof(Dati_Persona), 1, fp);
}

/*
 * Funzione : Ricerca
 * La funzione ricerca sequenzialmente il record dp avente il campo dati
 * codice uguale alla stringa password nel file puntato da fp. Se il record
 * non esiste viene restituito -1 altrimenti viene restituita la posizione
 * del record.
 */

long Ricerca(char *password, FILE *fp)
{
   Dati_Persona dp;
   long i = 0;

   while(!feof(fp)) {
       if (!feof(fp)) {
	  fseek(fp, i*sizeof(Dati_Persona), 0);
	  fread(&dp, sizeof(Dati_Persona), 1, fp);
	  if(strcmp(password, dp.codice) == 0)
	      return(i);
	  i++;
       }
   }
   return -1;
}

/*
 * Funzione : AggiungiEstratto
 * Uso : AggiungiEstratto(cognome, nome, saldo, nuovi_soldi);
 * La funzione memorizza nel file ESTRATTO.CNT un operazione di prelievo o
 * di deposito. Viene memorizzata la data del giorno (utilizzando la
 * funzione getdate, che legge direttamente nell'orologio del sistema),
 * il cognome e il nome del cliente, il nuovo saldo e quanti soldi sono
 * stati prelevati o depositati.
 */

void AggiungiEstratto(char *cognome, char *nome, long saldo, long nuovi_soldi)
{
  FILE *fd;
  Operazione estr;
  struct date d;

  if((fd = fopen("ESTRATTO.CNT", "ab"))==NULL)
	 fd = fopen("ESTRATTO.CNT", "wb");

  strcpy(estr.cognome, cognome);
  strcpy(estr.nome, nome);
  estr.soldi = nuovi_soldi;
  estr.nuovo_saldo = saldo + nuovi_soldi;
  getdate(&d);
  estr.giorno = d.da_day;
  estr.mese = d.da_mon;
  estr.anno = d.da_year;
  fwrite(&estr, sizeof(Operazione), 1, fd);
  fclose(fd);
}