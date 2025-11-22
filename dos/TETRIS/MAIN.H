/*
 * File : main.h
 *
 * Questo file contiene i prototipi delle procedure del gioco TETRIS C++
 *
 */

#ifndef _MAIN_H
#define _MAIN_H

// Messaggi del gioco
const string TITLE = "T E T R I S   C + +    Ver 1.0";
const string EXIT_MSG = "Bye !";

// Nome file che memorizza i punteggi record e il loro numero sul file.
const string FILE_RECORDS = "TETRIS.REC";
const int N_RECORDS = 10;

// Tasto per uscire dal programma
const char EXIT_KEY = 'q';

// Visualizza la schermata principale
void InitScreen(void);
// Visualizza il titolo del programma
void ShowTitle(void);
// Visualizza i tasti a disposizione del giocatore
void ShowKeys(void);
// Visualizza il messaggio iniziale
void ShowInitMessagge(void);
// Cancella il messaggio iniziale
void RemoveInitMessagge(void);
// Inizia una partita
void StartGame(void);
// Visualizza i vari dati della partita
void ShowData(void);
// Esce dal programma
void ExitGame(void);
// Visualizza i punteggi record
void CheckFile(void);
// Controlla se il punteggio ottenuto dal giocatore pu• essere fra i record
void CheckRecords(void);
// Cancella i punteggi record dallo schermo
void RemoveRecords(void);
// Aggiorna il file dopo che il giocatore raggiunge un punteggio record
void UpdateFile(void);

#endif