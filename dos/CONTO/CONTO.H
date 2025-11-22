/*
 * File : CONTO.H
 * Questa intefaccia contiene le dichiarazioni delle strutture dati del
 * programma CONTO e delle procedure del programma.
 */

#ifndef _conto_h
#define _conto_h

/*
 * Struttura : Dati_Persona
 * Questa struttura contiene i vari dati del cliente.
 */

typedef struct {
		 char codice[7];
		 char cognome[21];
		 char nome[21];
		 char indirizzo[21];
		 char citta[21];
		 char prov[3];
		 char data[9];
		 char telefono[16];
		 long saldo;
	       } Dati_Persona;

/*
 * Struttura : Operazione
 * Questa struttura contiene tutti i dati che devono essere memorizzati
 * dopo un'operazione di prelievo o deposito.
 */

typedef struct {
		 char cognome[21];
		 char nome[21];
		 char giorno;
		 char mese;
		 int anno;
		 long soldi;
		 long nuovo_saldo;
	       } Operazione;

/*
 * Funzione : AperturaConto
 * Uso : AperturaConto();
 * Questa procedura permette l'apertura di un conto.
 */

void AperturaConto(void);

/*
 * Funzione : DepositoSoldi
 * Uso : DepositoSoldi();
 * Questa procedura permette il deposito di soldi da parte di un cliente.
 */

void DepositoSoldi(void);

/*
 * Funzione : PrelievoSoldi
 * Uso : PrelievoSoldi();
 * Questa procedura permette il prelievo di soldi da parte di un cliente.
 */

void PrelievoSoldi(void);

/*
 * Funzione : EstrattoConto
 * Uso : EstrattoConto();
 * Questa procedura permette di leggere l'estratto conto di un cliente.
 */

void EstrattoConto(void);

#endif