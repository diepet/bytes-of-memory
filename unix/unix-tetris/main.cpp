#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include "sstring.h"
#include "graptext.h"
#include "random.h"
#include "coordin.h"
#include "piece.h"
#include "table.h"
#include "record.h"


const string TITLE = "T E T R I S   C + +    Ver 1.0";
const string EXIT_MSG = "Bye !";

const string FILE_RECORDS = "TETRIS.REC";
const int N_RECORDS = 10;

const char EXIT_KEY = 'q';

void InitScreen(void);
void ShowTitle(void);
void ShowKeys(void);
void ShowInitMessagge(void);
void RemoveInitMessagge(void);
void StartGame(void);
void ShowData(void);
void ExitGame(void);
void CheckFile(void);
void CheckRecords(void);
void RemoveRecords(void);
void UpdateFile(void);

Table tab(20, 10);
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

void ShowTitle(void)
{
    Gotoxy(37, 3);
    cout << TITLE;
}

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

void ShowInitMessagge(void)
{
    Gotoxy(30, 5);
    cout << "Press a key to start playing or '" << EXIT_KEY << "' to exit";
}

void RemoveInitMessagge(void)
{
    Gotoxy(30, 5);
    for(int i=0; i<45; i++) cout << ' ';
}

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

void ShowData(void)
{
    Gotoxy(28, 10);
    cout << "Score : " << tab.Score();
    Gotoxy(28, 12);
    cout << "Lines : " << tab.Lines();
    Gotoxy(28, 14);
    cout << "Level : " << tab.Level();
}

void ExitGame(void)
{
    ClearScreen();
    cout << EXIT_MSG << endl << endl;
    exit(0);
}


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

void RemoveRecords(void)
{
    for(int i=0; i<N_RECORDS + 1; i++) {
	Gotoxy(50, 7 + i);
	cout << "                          ";
    }
}

void UpdateFile(void)
{
    ofstream wf(FILE_RECORDS, ios::out);

    for(int i=0; i<N_RECORDS; i++) {
       wf << records[i];
    }

    wf.close();
}