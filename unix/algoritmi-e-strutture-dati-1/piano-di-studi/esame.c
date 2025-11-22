/*
 * File : Esame.C
 * 
 * Contiene le implementazioni dei metodi della classe Esame dichiarata 
 * in Esame.h
 *
 */

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <iostream.h>
#include <fstream.h>
#include "Esame.h"

// Costruttore di default
Esame::Esame(void) : anno(0), n(0)
{
    nome[0] = '\0';
    for(int i=0; i<MAX_PROPEUDICITA; i++) prop[i] = -1;
}


// Costruttore : vengono passati il nome dell'esame e l'anno di appartenenza.
Esame::Esame(const char *s, short a) : anno(a), n(0)
{
    assert(s);
    strcpy(nome, s);
    for(int i=0; i<MAX_PROPEUDICITA; i++) prop[i] = -1;
}

// Costruttore orientato agli oggetti
Esame::Esame(const Esame& x) : anno(x.anno), n(x.n)
{
    strcpy(nome, x.nome);
    for(int i=0; i<MAX_PROPEUDICITA; i++) prop[i] = x.prop[i];
}

// Operatore di assegnamento
Esame& Esame::operator = (const Esame &x)
{
    anno = x.anno;
    n = x.n;
    strcpy(nome, x.nome);
    for(int i=0; i<MAX_PROPEUDICITA; i++) prop[i] = x.prop[i];
    return *this;
}

// Operatore di assegnamento tra un esame e una stringa di caratteri
Esame& Esame::operator = (const char *s)
{
    strcpy(nome, s);
    return *this;
}

// Operatore di uguaglianza tra due esami : controlla l'uguaglianza dei nomi
// dell'esame.
int Esame::operator == (const Esame &x) const
{
    return !strcmp(nome, x.nome);
}

// Operatore di disuguaglianza : controlla se i nomi dei due esami sono diversi
int Esame::operator != (const Esame &x) const
{
    return strcmp(nome, x.nome);
}

// operatore di output di un oggetto Esame
ostream& operator << (ostream& os ,const Esame &es)
{
   os << es.nome << " " << es.anno;

   return os;
}

// Aggiunge una propeudicita' all'esame : il valore che gli passiamo 
// e' l'indice di un vettore di Esami che punta all'esame a cui e' 
// propedeutico.
Esame& Esame::AggiungiPropeudicita(int x)
{
    if(n < MAX_PROPEUDICITA) prop[n++] = x;
    else {
	 cerr << "\nErrore -> Non e' possibile aggiungere altre prop." << endl;
	 exit(-1);
    }
    return *this;
}

// Scrive il nome dell'esame
inline Esame& Esame::ScriviNome(char *s)
{
   assert(s);
   strcpy(nome, s);
   return *this;
}

// Scrive l'anno dell'esame
inline Esame& Esame::ScriviAnno(short a)
{
   anno = a;
   return *this;
}







