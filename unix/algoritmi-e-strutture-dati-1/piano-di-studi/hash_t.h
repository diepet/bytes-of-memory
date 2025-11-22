/*
 * File : Hash_T.h
 *
 * Questa interfaccia permette di gestire oggetti della classe HashTable.
 * La classe implementa una tabella Hash di oggetti Esame che sfrutta 
 * l'open addressing.
 * Alla classe devono essere passati la dimensione della tabella hash e
 * la funzione di hashing
 */

#ifndef _Hash_T_h
#define _Hash_T_h

#include <iostream.h>
#include <LEDA/graph.h>
#include "Esame.h"

// Oggetto esame constante che indica la casella vuota nella tabella Hash
const Esame NIL("NIL");
// Oggetto esame constante che indica la casella cancellata nella tabella Hash
const Esame DELETED("DELETED");

class HashTable {
public:
               /* METODI DI GESTIONE */	 
               HashTable() : tab(0), hashing(0), size(0) { }
	       HashTable(int dim, int (*f)(const Esame&, int, int));
	       HashTable(const HashTable&);
	       ~HashTable(void);
	       HashTable& Init_Hash(int dim, int (*f)(const Esame&, int, int));
 
               /* METODI DI ACCESSO */
	       int Dimensione(void) const {  return size;  }
               Esame& operator [] (int i);
	       Esame operator [] (int i) const;
	       int Insert(const Esame &k);
	       int Search(const char *nome) const;
	       friend ostream& operator << (ostream&, const HashTable&);
                  
private:
               /* MEMBRI */    
 	       Esame *tab;    // vettore di oggetti Esame
	       int (*hashing)(const Esame&, int, int); // funzione hashing
	       int size;     // dimensione tabella hash
               
	       /* METODI DI SUPPORTO */
               void Verifica(int i) const;
};

// Funzione hash : implementa la scansione lineare
// h(k, i) = (h'(k) + i) mod m
int LinearProbing(const Esame &k, int i, int m);

#endif








