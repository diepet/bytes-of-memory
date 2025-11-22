/*
 * File : main.cpp
 *
 *                              TETRIS C++
 *
 * 	    	      Realizzato da Diego Pettisani
 *
 *                                1998
 *
 */

#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include "sstring.h"
#include "GrapText.h"
#include "Random.h"
#include "Coordin.h"
#include "Piece.h"
#include "Table.h"
#include "Record.h"
#include "main.h"

// Tavolo del gioco
Table tab(20, 10);
// Vettore contenente i punteggi record
Record records[N_RECORDS];

void main(void)
{
    char ch;
    Randomize();
    while(1) {
       InitScreen();
       ch = GetKey();
       if(ch != EXIT_KEY)  StartGame();
       else ExitGame();
    }
}

// Visualizza la schermata principale
void InitScreen(void)
{
    ClearScreen();
    tab.Reset();
    tab.Show();
    ShowTitle();
    ShowKeys();
    ShowInitMessagge();
    CheckFile();
}

// Visualizza il titolo del programma
void ShowTitle(void)
{
    Gotoxy(37, 3);
    cout << TITLE;
}

// Visualizza i tasti a disposizione del giocatore
void ShowKeys(void)
{
    Gotoxy(47, 19);
    cout << "Keys for playing : ";
    Gotoxy(40, 21);
    cout << "Move Left : '" << LEFT_KEY << "' Move Right : '" << RIGHT_KEY
	 << "'";
    Gotoxy(38, 22);
    cout << "Rotate Left : '" << LEFT_ROTATE_KEY << "' Rotate Right : '"
	 << RIGHT_ROTATE_KEY << "'";
    Gotoxy(48, 23);
    cout << "Fast Fall : '" << DOWN_KEY << "'";
}

// Visualizza il messaggio iniziale
void ShowInitMessagge(void)
{
    Gotoxy(30, 5);
    cout << "Press a key to start playing or '" << EXIT_KEY << "' to exit";
}

// Cancella il messaggio iniziale
void RemoveInitMessagge(void)
{
    Gotoxy(30, 5);
    for(int i=0; i<45; i++) cout << ' ';
}

// Inizia una partita
void StartGame(void)
{
    Piece *current, *next;

    RemoveInitMessagge();
    Gotoxy(28, 7);
    cout << "NEXT :";
    tab.Reset();
    ShowData();
    current = GetRandomPiece();
    while(1) {
	next = GetRandomPiece();
	next->Draw(37, 6);
	if(tab.ThrowPiece(*current)) {
	    ShowData();
	    next->Erase(37, 6);
	    delete current;
	    current = next;
	} else {
	    delete current;
	    delete next;
	    Gotoxy(3, 13);
	    cout << " G A M E   O V E R ";
	    GetKey();
	    CheckRecords();
	    return;
	}
    }
}

// Visualizza i vari dati della partita
void ShowData(void)
{
    Gotoxy(28, 10);
    cout << "Score : " << tab.Score();
    Gotoxy(28, 12);
    cout << "Lines : " << tab.Lines();
    Gotoxy(28, 14);
    cout << "Level : " << tab.Level();
}

// Esce dal programma
void ExitGame(void)
{
    ClearScreen();
    cout << EXIT_MSG << endl << endl;
    exit(0);
}

// Visualizza i punteggi record
void CheckFile(void)
{
    int i;
    ifstream rf(FILE_RECORDS, ios::in);

    Gotoxy(53, 7);
    cout << "R E C O R D S";
    if(rf)
       for(i=0; i<N_RECORDS; i++) {
	    rf >> records[i];
	    Gotoxy(50, 8 + i);
	    cout.width(2);
	    cout << i + 1 << ") " << records[i];
       }
    else {
	ofstream wf(FILE_RECORDS, ios::out);
	   for(i=0; i<N_RECORDS; i++) {
	       wf << records[i];
	       Gotoxy(50, 8 + i);
	       cout << i + 1 << ") " << records[i];
	   }
	wf.close();
    }
    rf.close();
}

// Controlla se il punteggio ottenuto dal giocatore pu• essere fra i record
void CheckRecords(void)
{
    if(tab.Score() == 0) return;

    Record rec;
    char buffer[MAX_NAME + 1];
    int i, j;

    for(i=0; i<N_RECORDS && tab.Score() < records[i].Score(); i++);

    if(i < N_RECORDS) {
	for(j=N_RECORDS-1; j>=i; j--) records[j + 1] = records[j];
	RemoveRecords();
	Gotoxy(50, 7);
	cout << "   CONGRATULATIONS !";
	Gotoxy(50, 8);
	cout << "Please insert your name";
	Gotoxy(55, 10);
	cout << i + 1 << ") ";
	Gotoxy(58, 10);
	for(j=0; j<MAX_NAME; j++) cout << '.';
	Gotoxy(58, 10);
	cin.getline(buffer, MAX_NAME);
	rec.Name(buffer);
	rec.Score(tab.Score());
	records[i] = rec;
	UpdateFile();
    }
}

// Cancella i punteggi record dallo schermo
void RemoveRecords(void)
{
    for(int i=0; i<N_RECORDS + 1; i++) {
	Gotoxy(50, 7 + i);
	cout << "                          ";
    }
}

// Aggiorna il file dopo che il giocatore raggiunge un punteggio record
void UpdateFile(void)
{
    ofstream wf(FILE_RECORDS, ios::out);

    for(int i=0; i<N_RECORDS; i++) {
       wf << records[i];
    }

    wf.close();
}