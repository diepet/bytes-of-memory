/*
 * File Sstring.cpp
 *
 * Questo file contiene le implentazioni dei metodi della classe string
 * definita in Sstring.h
 */

#include <iostream.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "sstring.h"

// Costruttore : viene passato la stringa da memorizzare.
string::string(const char *str)
{
   assert(str);
   size = strlen(str);
   sp = new char[size + 1];
   assert(sp);
   strcpy(sp, str);
}

// Costruttore orientato agli oggetti
string::string(const string& x) : size(x.size), sp(0)
{
   if(x.size > 0) {
     sp = new char[x.size + 1];
     assert(sp);
     strcpy(sp, x.sp);
   }
}

// Operatore di uguaglianza
string& string::operator = (const string &x)
{
   if(sp == x.sp) return *this;
   if(sp) delete [] sp;
   sp = new char[x.size + 1];
   assert(sp);
   strcpy(sp, x.sp);
   size = x.size;
   return *this;
}

// Operatore di uguaglianza
int string::operator == (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) == 0;
   else return 0;
}

// Operatore di disuguaglianza
int string::operator != (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) != 0;
   else return 1;
}

// Operatore di confronto
int string::operator <= (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) <= 0;
   else return !sp && x.sp;
}

// Operatore di confronto
int string::operator >= (const string &x) const
{
   if(!sp && !x.sp) return 1;
   if(sp && x.sp) return strcmp(sp, x.sp) >= 0;
   else return sp && !x.sp;
}

// Operatore di confronto
int string::operator < (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) < 0;
   else return !sp && x.sp;
}

// Operatore di confronto
int string::operator > (const string &x) const
{
   if(!sp && !x.sp) return 0;
   if(sp && x.sp) return strcmp(sp, x.sp) > 0;
   else return sp && !x.sp;
}

// Operatore di concatenazione
string& string::operator += (const string& x)
{
   if(sp && x.sp) {
       char *temp = new char[size + x.size + 1];
       assert(temp);
       strcpy(temp, sp);
       strcat(temp, x.sp);
       delete [] sp;
       sp = temp;
       size += x.size;
   } else if(!sp) *this = x;
   return *this;
}

// Operatore di somma. La somma delle due stringhe viene restituita.
string string::operator + (const string& x) const
{
   string sum;
   if(sp && x.sp) {
       char *temp = new char[size + x.size + 1];
       assert(temp);
       strcpy(temp, sp);
       strcat(temp, x.sp);
       sum = temp;
       delete [] temp;
   } else if(!sp && x.sp) sum = x;
   else if(sp && !x.sp) sum = *this;
   return sum;
}

// METODO DI SUPPORTO :
// Stampa l'errore di indicizzazione ed esce dal programma.
// Anche se ä inutile la funzione restituisce un valore, poichä la funzione
// viene chiamata in un if condizionale (l'operatore : ?) e se la funzione
// non restituisse niente il compilatore darebbe errore.
char string::error_index(void) const
{
   cerr << "Error : Index of a string mistaken" << endl;
   exit(-1);
   return 0;
}

// Stampa su un flusso di output la stringa x
ostream& operator << (ostream& os, const string &x)
{
   os << x.sp;
   return os;
}

// Inserisce una stringa da un flusso di input
istream& operator >> (istream& is, string &x)
{
   char buffer[256];
   is.get(buffer, 256);
   x = buffer;
   return is;
}