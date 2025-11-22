#include <iostream.h>
#include <assert.h>
#include "mylib\sstring.h"

const string NIL = "NIL";
const string DELETED = "DELETED";

template <class T>
class OpenHashTable {
public:
	    /* METODI DI GESTIONE */
	    OpenHashTable() : tab(0), hashing(0), size(0) { }
	    OpenHashTable(int dim, int (*f)(const T&, int, int));
	    OpenHashTable(const OpenHashTable&);
	    ~OpenHashTable(void);
	    OpenHashTable<T>& InitHash(int dim, int (*f)(const T&, int, int));
	    OpenHashTable<T>& operator = (const OpenHashTable &);

	    /* METODI DI ACCESSO */
	    int Dimension(void) const {  return size;  }
	    T operator [] (int i) const;
	    int Insert(const T &k);
	    int Search(const T &k) const;
	    int Remove(const T &k);
	    friend ostream& operator << (ostream&, const OpenHashTable&);

private:
	    /* MEMBRI */
	    T *tab;    // vettore di oggetti
	    int (*hashing)(const T&, int, int); // funzione hashing
	    int size;     // dimensione tabella hash

	    /* METODI DI SUPPORTO */
	    void Verifica(int i) const;
};

// Funzione hash : implementa la scansione lineare
// h(k, i) = (h'(k) + i) mod m
int LinearProbing(const string &k, int i, int m);

void main(void)
{
   OpenHashTable<string> h(20, LinearProbing);
   h.Insert("napoli");
   h.Insert("milano");
   h.Insert("roma");
   h.Insert("roma");
   h.Remove("roma");
   h.Remove("roma");
   OpenHashTable<string> a = h;
   cout << a << h.Search("roma") << endl;
}

// Costruttore : Alla tabella hash devono essere passati la dimensione e
// la funzione di hashing
template <class T>
OpenHashTable<T>::OpenHashTable(int dim, int (*f)(const T&, int, int))
: size(dim), hashing(f)
{
    assert(dim > 0);

    tab = new T[dim];
    assert(tab);

    for(int i=0; i<dim; i++)
       tab[i] = NIL;
}

// Costruttore orientato agli oggetti
template <class T>
OpenHashTable<T>::OpenHashTable(const OpenHashTable<T>& t)
: tab(0), size(t.size), hashing(t.hashing)
{
    if(t.size) {
       tab = new T[t.size];
       assert(tab);
       for(int i=0; i<size; i++) tab[i] = t.tab[i];
    }
}

// Distruttore
template <class T>
OpenHashTable<T>::~OpenHashTable(void)
{
    delete [] tab;
}

// Inizializza i valori di una tabella hash definita dal costruttore
// di default, se e' gia' stata inizializzata i valori precedenti non
// vengono modificati
template <class T>
OpenHashTable<T>& OpenHashTable<T>::InitHash(int dim, int (*f)(const T&, int, int))
{
    if (tab) return *this;
    assert(dim > 0);

    tab = new T[dim];
    assert(tab);
    size = dim;
    hashing = f;

    for(int i=0; i<dim; i++)
       tab[i] = NIL;
    return *this;
}

template <class T>
OpenHashTable<T>& OpenHashTable<T>::operator = (const OpenHashTable<T> &t)
{
    if(tab == t.tab) return *this;

    if(tab) delete [] tab;

    tab = new T[t.size];
    assert(tab);
    size = t.size;
    hashing = t.hashing;
    for(int i=0; i<size; i++)  tab[i] = t.tab[i];
    return *this;
}

// Legge l'i-esimo elemento della tabella hash
template <class T>
T OpenHashTable<T>::operator [] (int i) const
{
    Verifica(i);
    return tab[i];
}

template <class T>
int OpenHashTable<T>::Insert(const T &k)
{
   int i = 0, j;

   do {
	j = hashing(k, i, size);
	if(tab[j] == NIL || tab[j] == DELETED) {
	     tab[j] = k;
	     return j;
	} else i++;
   } while(i < size);
   return -1;
}

template <class T>
int OpenHashTable<T>::Search(const T &k) const
{
   int i = 0, j;

   do {
	j = hashing(k, i, size);
	if(k == tab[j]) return j;
	i++;
   } while( (tab[j] != NIL) && (i < size) );
   return -1;
}

template <class T>
int OpenHashTable<T>::Remove(const T &k)
{
   int pos = Search(k);
   if(pos != -1) tab[pos] = DELETED;
   return pos;
}

// Verifica se l'indice della tabella e' corretto
template <class T>
inline void OpenHashTable<T>::Verifica(int i) const
{
   assert(i >= 0 && i < size);
}

// Stampa il contenuto della tabella hash su un flusso di output
template <class T>
ostream& operator << (ostream& os, const OpenHashTable<T>& t)
{
   for(int i=0; i<t.size; i++) {
       os << i << ") " << t.tab[i] << endl;
   }
   return os;
}

int LinearProbing(const string &k, int i, int m)
{
   long val = 0;
   int len = k.length();

   for(int j=0; j<len; j++)
	val += k[j];
   return (val + i) % m;
}
