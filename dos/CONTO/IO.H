/*
 * File : IO.H
 * Questa intefaccia contiene tutte le funzioni di input/output del
 * programma CONTO.
 */

#ifndef _io_h
#define _io_h

#include "conto.h"

/*
 * Funzione : GetPassword
 * Uso : GetPassword(codice);
 * La funzione permette di inserire una password che viene memorizzato
 * nella stringa codice. Quando viene premuto un tasto non viene
 * visualizzato sullo schermo il carattere ma sempre un *.
 */

void GetPassword(char *codice);

/*
 * Funzione : Inserisci_dati
 * Uso : Inserisci_dati(dato);
 * La funzione inserisce in coda al file CONTO.MIO la struttura dati.
 */

void Inserisci_dati(Dati_Persona dati);

/*
 * Funzione : LeggiRecord
 * Uso : dato = LeggiRecord(pos, fp);
 * La funzione restituisce il record letto in posizione pos nel file
 * puntato da fp.
 */

Dati_Persona LeggiRecord(long pos, FILE *fp);

/*
 * Funzione : ScriviRecord
 * Uso : dato = ScriviRecord(pos, fp);
 * La funzione scrive il record dp in posizione pos nel file puntato da fp.
 */

void ScriviRecord(Dati_Persona dp, long pos, FILE *fp);

/*
 * Funzione : Ricerca
 * Uso : pos = Ricerca(codice, fp);
 * La funzione ricerca nel file puntato da fp il record di tipo
 * Dati_Persona avente il campo codice uguale a quello di password.
 * Se il record esiste la funzione restituisce la sua posizione, altrimenti
 * restituisce -1;
 */

long Ricerca(char *password, FILE *fp);

/*
 * Funzione : AggiungiEstratto
 * Uso : AggiungiEstratto(cognome, nome, saldo, nuovi_soldi);
 * La funzione memorizza nel file ESTRATTO.CNT una operazione di prelievo
 * o di deposito. Alla funzione dobbiamo passare il nome e il cognome del
 * cliente, il saldo precedente, e i soldi prelevati o depositati.
 */

void AggiungiEstratto(char *cognome, char *nome, long saldo, long nuovi_soldi);

#endif