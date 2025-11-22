#include <iostream.h>
#include <fstream.h>
#include "sstring.h"
#include "Record.h"


// Stampa il punteggio record sul video
ostream& operator << (ostream& os, const Record &x)
{
    int i = 0;
    if(x.name.length() > 0)
       for(; i<MAX_NAME && i<x.name.length(); i++) os << x.name[i];
    if(i < MAX_NAME) for(int j=i; j<MAX_NAME; j++) os << '.';
    os << ".." << x.score;
    return os;
}

// Salva il punteggio record su un file
ofstream& operator << (ofstream& outfile, const Record &x)
{
    outfile << '#' << x.name << '#' << endl;
    outfile << x.score << endl;

    return outfile;
}

// Estrae un punteggio record da un file di lettura
ifstream& operator >> (ifstream& infile, Record &x)
{
    char temp[MAX_NAME + 1];

    while(infile && infile.get() != '#');
    infile.getline(temp, MAX_NAME, '#');
    x.name = temp;
    infile >> x.score;

    return infile;
}