#include <iostream.h>
#include <assert.h>
#include "mylib\slist.h"
#include "mylib\sstring.h"


template <class T>
class HashTable {
public:
	    /* METODI DI GESTIONE */
	    HashTable() : tab(0), hashing(0), size(0) { }
	    HashTable(int dim, int (*f)(const T&, int));
	    HashTable(const HashTable&);
	    ~HashTable(void);
	    HashTable<T>& InitHash(int dim, int (*f)(const T&, int));
	    HashTable<T>& operator = (const HashTable &);

	    /* METODI DI ACCESSO */
	    int Dimension(void) const {  return size;  }
	    int Insert(const T &k);
	    int Search(const T &k) const;
	    int Remove(const T &k);
	    friend ostream& operator << (ostream&, const HashTable&);

protected:
	    /* MEMBRI */
	    Slist<T> *tab;    // vettore di liste singolarmente concatenate
	    int (*hashing)(const T&, int); // funzione hashing
	    int size;     // dimensione tabella hash
};

// Funzione hash : implementa il metodo della moltiplicazione
// h(k) = k mod m
int Multiply(const string &k, int m);

void main(void)
{
   HashTable<string> h(20, Multiply);
   h.Insert("napoli");
   h.Insert("milano");
   h.Insert("roma");
   h.Insert("maro");
  // h.Remove("maro");
//   h.Remove("roma");
   HashTable<string> a = h;
   cout << a << endl;
}

// Costruttore : Alla tabella hash devono essere passati la dimensione e
// la funzione di hashing
template <class T>
HashTable<T>::HashTable(int dim, int (*f)(const T&, int))
: size(dim), hashing(f)
{
    assert(dim > 0);

    tab = new Slist<T> [dim];
    assert(tab);
}

// Costruttore orientato agli oggetti
template <class T>
HashTable<T>::HashTable(const HashTable<T>& t) : size(t.size),
						 hashing(t.hashing), tab(0)
{
    if(t.size) {
       tab = new Slist<T> [t.size];
       assert(tab);
       for(int i=0; i<size; i++) tab[i] = t.tab[i];
    }
}

// Distruttore
template <class T>
HashTable<T>::~HashTable(void)
{
    delete [] tab;
}

// Inizializza i valori di una tabella hash definita dal costruttore
// di default, se e' gia' stata inizializzata i valori precedenti non
// vengono modificati
template <class T>
HashTable<T>& HashTable<T>::InitHash(int dim, int (*f)(const T&, int))
{
    if (tab) return *this;
    assert(dim > 0);

    tab = new Slist<T> [dim];
    assert(tab);
    size = dim;
    hashing = f;

    return *this;
}

template <class T>
HashTable<T>& HashTable<T>::operator = (const HashTable<T> &t)
{
    if(tab == t.tab) return *this;

    if(tab) delete [] tab;

    tab = new Slist<T> [t.size];
    assert(tab);
    size = t.size;
    hashing = t.hashing;
    for(int i=0; i<size; i++)  tab[i] = t.tab[i];
    return *this;
}

template <class T>
int HashTable<T>::Insert(const T &k)
{
   int j = hashing(k, size);
   tab[j].Push(k);
   return j;
}

template <class T>
int HashTable<T>::Search(const T &k) const
{
   int j = hashing(k, size);
   if(tab[j].Search(k)) return j;
   else return -1;
}

template <class T>
int HashTable<T>::Remove(const T &k)
{
   int j = hashing(k, size);

   if(!tab[j].IsEmpty()) {
      if(tab[j][tab[j].First()] == k) {
	  tab[j].Pop();
	  return j;
      } else {
	  slist_node temp = tab[j].SearchTrail(k);
	  if(temp) {
	     tab[j].Delete(temp, tab[j].Succ(temp));
	     return j;
	  }
      }
   }
   return -1;
}

// Stampa il contenuto della tabella hash su un flusso di output
template <class T>
ostream& operator << (ostream& os, const HashTable<T>& t)
{
   for(int i=0; i<t.size; i++) {
       os << i << ") " << t.tab[i] << endl;
   }
   return os;
}

int Multiply(const string &k, int m)
{
   long val = 0;
   int len = k.length();

   for(int j=0; j<len; j++)
	val += k[j];
   return val % m;
}
