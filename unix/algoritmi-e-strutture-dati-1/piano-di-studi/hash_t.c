#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <iostream.h>
#include "Hash_T.h"
#include "Esame.h"


// Costruttore : Alla tabella hash devono essere passati la dimensione e
// la funzione di hashing
HashTable::HashTable(int dim, int (*f)(const Esame&, int, int))
: size(dim), hashing(f)
{
    if(dim > 0) {
 	tab = new Esame[dim];
	assert(tab);
    } else {
	cerr << endl << "Dimensione della tabella hash errata !" << endl;
	exit(-1);
    }
    for(int i=0; i<dim; i++)
       tab[i] = NIL;
}

// Costruttore orientato agli oggetti
HashTable::HashTable(const HashTable& t)
: tab(new Esame[t.size]), size(t.size), hashing(t.hashing)
{
    assert(tab);
    for(int i=0; i<size; i++) tab[i] = t.tab[i];
}

// Distruttore
HashTable::~HashTable(void)
{
    delete [] tab;
}

// Inizializza i valori di una tabella hash definita dal costruttore 
// di default, se e' gia' stata inizializzata i valori precedenti non 
// vengono modificati
HashTable& HashTable::Init_Hash(int dim, int (*f)(const Esame&, int, int))
{ 
    if (tab) return *this;

    if (dim > 0) {
 	tab = new Esame[dim];
	assert(tab);
        size = dim;
        hashing = f;
    } else {
	cerr << endl << "Dimensione della tabella hash errata !" << endl;
	exit(-1);
    }
    for(int i=0; i<dim; i++)
       tab[i] = NIL;
    return *this;
}

// Legge l'i-esimo elemento della tabella hash
Esame& HashTable::operator [] (int i)
{
    Verifica(i);
    return tab[i];
}

// Legge l'i-esimo elemento della tabella hash
Esame HashTable::operator [] (int i) const
{
    Verifica(i);
    return tab[i];
}

// Inserisce un oggetto Esame nella tabella hash e restituisce la posizione.
// Se la tabella hash e' piena restituisce -1.
int HashTable::Insert(const Esame &k)
{
   int i = 0, j;

   do {
	j = hashing(k, i, size);
 	if(tab[j] == NIL) {
             tab[j] = k;
	     return j;
	} else i++;
   } while(i < size);
   return -1;
}

// Ricerca il nome di un esame nella tabella hash. Se l'esame e' presente 
// restituisce la posizione altrimenti restituisce -1.
int HashTable::Search(const char *nome) const
{
   int i = 0, j;
   Esame k(nome);

   do {
	j = hashing(k, i, size);
	if(k == tab[j]) return j;
	i++;
   } while( (tab[j] != NIL) && (i < size) );
   return -1;
}

// Verifica se l'indice della tabella e' corretto 
void HashTable::Verifica(int i) const
{
   if(i < 0 && i >= size) {
       cerr << "Errore di indicizzazione della tabella hash" << endl;
       exit(-1);
   }
}

// Stampa il contenuto della tabella hash su un flusso di output
ostream& operator << (ostream& os, const HashTable& t)
{
   for(int i=0; i<t.size; i++) {
       os << i << ") " << t.tab[i].LeggiNome() << t.tab[i].LeggiAnno() << endl;
   }
   return os;
}

// Funzione hash che implementa la scansione lineare.
// La funzione hash e' :
// h(k, i) = (h'(k) + i) mod m
int LinearProbing(const Esame &k, int i, int m)
{
   long val = 0;
   char buffer[256];
   int len;

   strcpy(buffer, k.LeggiNome());
   len = strlen(buffer);
   for(int j=0; j<len; j++)
	val += buffer[j];
   return (val + i) % m;
}


















