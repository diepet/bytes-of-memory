/*
 * File : Matrix.h
 *
 * Questo file contiene la definizione e l'implementazione dei metodi
 * della classe Matrix.
 * La classe permette di gestire matrici dinamiche, con varie operazioni
 * possibili su di essi, tra cui : copia e confronto d'uguaglianza.
 * Inoltre la classe controlla anche la correttezza dell'indicizzazione della
 * matrice.
 * Gli oggetti appartenenti all'array deve avere l'operatore << per la stampa
 * a video di un oggetto. Altrimenti il compilatore dar… errore.
 * In pi— Š consigliato implementare il costruttore di default e quello
 * orientato agli oggetti, altrimenti potrebbero esserci dei problemi.
 */

#ifndef _MATRIX_H
#define _MATRIX_H

#include <iostream.h>
#include <assert.h>
#include <stdlib.h>

template <class T>
class Matrix {
public:
	       Matrix() : mp(0), rows(0), columns(0) { }
	       Matrix(int r, int c = 1);
	       Matrix(int r, int c, const T &item);
	       Matrix(const Matrix<T> &);
	       ~Matrix() { if(mp) delete [] mp; }
	       Matrix<T>& InitMatrix(int r, int c);
	       Matrix<T>& InitMatrix(int r, int c, const T &item);
	       Matrix<T>& InitMatrix(const T &item);
	       Matrix<T>& operator = (const Matrix<T> &);
	       T& operator () (int r, int c);
	       T operator () (int r, int c) const;
	       int operator == (const Matrix<T> &) const;
	       int operator != (const Matrix<T> &) const;
	       int Size(void) const { return rows * columns; }
	       int Rows(void) const { return rows; }
	       int Columns(void) const { return columns; }
	       Matrix<T>& Rows(int r);
	       Matrix<T>& Columns(int c);
	       Matrix<T>& Row(int r, const T &item);
	       Matrix<T>& Column(int c, const T &item);
	       Matrix<T>& CopyRow(int dr, int sr);
	       friend ostream& operator << (ostream& os, const Matrix<T> &x);
protected:
	       int rows, columns;
	       T *mp;

	       int ErrorIndex(void) const;
};


// Costruttore a cui vengono passati le dimensioni della matrice.
template <class T>
Matrix<T>::Matrix(int r, int c) : rows(r), columns(c), mp(new T[r * c])
{
   assert(mp && r > 0 && c > 0);
}

// Costruttore a cui vengono passati le dimensioni della matrice e l'oggetto
// con cui inizializzare tutti gli elementi della matrice.
template <class T>
Matrix<T>::Matrix(int r, int c, const T &item) : rows(r), columns(c),
						 mp(new T[r * c])
{
   assert(mp && r > 0 && c > 0);
   int dim = r * c;
   for(int i=0; i<dim; i++) mp[i] = item;
}

// Costruttore orientato agli oggetti
template <class T>
Matrix<T>::Matrix(const Matrix<T>& x) : rows(x.rows), columns(x.columns),
					mp(0)
{
   if(x.rows > 0 && x.columns > 0) {
      mp = new T[x.rows * x.columns];
      assert(mp);
      int dim = x.rows * x.columns;
      for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   }
}

// Inizializza una matrice creata dal costruttore di default passandogli le
// dimensioni. Se la matrice Š gi… stata inizializzata essa viene distrutta.
template <class T>
Matrix<T>& Matrix<T>::InitMatrix(int r, int c)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new T[r * c];
   assert(mp);
   rows = r;
   columns = c;
   return *this;
}

// Inizializza una matrice creata dal costruttore di default passandogli le
// dimensioni e l'oggetto con cui inizializzare gli elementi della matrice.
// Se la matrice Š gi… stata inizializzata essa viene distrutta.
template <class T>
Matrix<T>& Matrix<T>::InitMatrix(int r, int c, const T &item)
{
   assert(r > 0 && c > 0);
   if(mp) delete [] mp;
   mp = new T[r * c];
   assert(mp);
   rows = r;
   columns = c;
   int dim = r*c;
   for(int i=0; i<dim; i++) mp[i] = item;
   return *this;
}

// Inizializza tutti gli elementi della matrice con item.
template <class T>
Matrix<T>& Matrix<T>::InitMatrix(const T &item)
{
   for(int i=0; i<rows*columns; i++)  mp[i] = item;
   return *this;
}

template <class T>
Matrix<T>& Matrix<T>::operator = (const Matrix<T> &x)
{
   if(mp == x.mp) return *this;
   if(mp) delete [] mp;
   int dim = x.rows * x.columns;
   mp = new T[dim];
   assert(mp);
   for(int i=0; i<dim; i++) mp[i] = x.mp[i];
   rows = x.rows;
   columns = x.columns;
   return *this;
}

// Operatore di indicizzazione della matrice
template <class T>
inline T& Matrix<T>::operator () (int r, int c)
{
   return (mp && r >= 0 && r < rows && c >= 0 && c < columns) ?
	   mp[r * columns + c] : (ErrorIndex(), mp[rows * columns]);
}

// Operatore di indicizzazione della matrice
template <class T>
inline T Matrix<T>::operator () (int r, int c) const
{
   return (mp && r >= 0 && r < rows && c >= 0 && c < columns) ?
	   mp[r * columns + c] : (ErrorIndex(), mp[rows * columns]);
}

// Operatore di confronto d'uguaglianza
template <class T>
int Matrix<T>::operator == (const Matrix<T> &x) const
{
   if(!mp && !x.mp) return 1;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i == dim;
   } else return 0;
}

// Operatore di confronto di disuguaglianza
template <class T>
int Matrix<T>::operator != (const Matrix<T> &x) const
{
   if(!mp && !x.mp) return 0;
   if(rows == x.rows && columns == x.columns && mp && x.mp) {
       int dim = rows * columns;
       for(int i = 0; i<dim && mp[i] == x.mp[i]; i++);
       return i != dim;
   } else return 1;
}

// Modifica il numero di righe della matrice
template <class T>
Matrix<T>& Matrix<T>::Rows(int r)
{
   if(r <= 0) {
       cerr << "Error : New dimension of the Rows of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(r != rows) {
       T *temp = new T[r * columns];
       assert(temp);
       if(r < rows)
	  for(int i=0; i<r*columns; i++) temp[i] = mp[i];
       else
	  for(int i=0; i<rows*columns; i++) temp[i] = mp[i];
       rows = r;
       delete [] mp;
       mp = temp;
   }
   return *this;
}

// Modifica il numero di colonne della matrice
template <class T>
Matrix<T>& Matrix<T>::Columns(int c)
{
   if(c <= 0) {
       cerr << "Error : New dimension of the Columns of a Matrix mistaken" << endl;
       exit(-1);
   }
   if(c != columns) {
       int i, j;
       T *temp = new T[rows * c];
       assert(temp);
       int sup = (c < columns) ? c : columns;
       for(i=0; i<rows; i++)
	  for(j=0; j<sup; j++)
	     temp[i * c + j] = mp[i * columns + j];
       columns = c;
       delete [] mp;
       mp = temp;
   }
   return *this;
}

// Assegna a tutti gli elementi della riga r l'oggetto item.
template <class T>
Matrix<T>& Matrix<T>::Row(int r, const T &item)
{
   if(r >= 0 && r < rows) {
      int start = r * columns, end = start + columns;
      for(int i=start; i<end; i++) mp[i] = item;
   } else {
      cerr << "Error : Matrix Row does not exist" << endl;
      exit(-1);
   }
   return *this;
}

// Assegna a tutti gli elementi della colonna c l'oggetto item.
template <class T>
Matrix<T>& Matrix<T>::Column(int c, const T &item)
{
   if(c >= 0 && c < columns) {
      for(int i=0; i<rows; i++) mp[i * columns + c] = item;
   } else {
      cerr << "Error : Matrix Column does not exist" << endl;
      exit(-1);
   }
   return *this;
}

// Stampa a video il contenuto di una matrice.
template <class T>
ostream& operator << (ostream& os, const Matrix<T> &x)
{
   int i, j;
   os << endl;
   for(i=0; i<x.rows; i++) {
       for(j=0; j<x.columns; j++)
	  os << x.mp[i * x.columns + j] << ' ';
       os << endl;
   }
   return os;
}

// Copia nella riga dr il contenuto della riga sr;
template <class T>
Matrix<T>& Matrix<T>::CopyRow(int dr, int sr)
{
   if(dr >= 0 && dr < rows && sr >= 0 && sr < rows)
       for(int i=0; i<columns; i++)
	   mp[dr * columns + i] = mp[sr * columns + i];
   else {
       cerr << "Error : Destination or source row in called to CopyRow() mistaken" << endl;
       exit(-1);
   }
   return *this;
}


// METODO DI SUPPORTO :
// Stampa l'errore di indicizzazione ed esce dal programma.
// Anche se Š inutile la funzione restituisce un valore, poichŠ la funzione
// viene chiamata in un if condizionale (l'operatore : ?) e se la funzione
// non restituisse niente il compilatore darebbe errore.
template <class T>
int Matrix<T>::ErrorIndex(void) const
{
   cerr << " Error : Indexes of a Matrix mistaken" << endl;
   exit(-1);
   return 0;
}

// Istanziazioni :
static Matrix<int> MatInt;

#endif