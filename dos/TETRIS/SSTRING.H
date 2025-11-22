/*
 * File : Sstring.h
 *
 * Questo file contiene la definizione della classe string.
 * La classe permette di gestire stringhe dinamiche, con varie operazioni
 * possibili su di esse, tra cui : concatenazione, copia, confronto
 * d'uguaglianza, confronto di minoranza, ecc.
 * Inoltre la classe controlla anche la correttezza dell'indicizzazione di
 * una stringa.
 */

#ifndef _SSTRING_H
#define _SSTRING_H

#include <iostream.h>

class string {
public:
	       string() : sp(0), size(0) { }
	       string(const char *);
	       string(const string &);
	       ~string() { if(sp) delete [] sp; }
	       operator const char* () const { return sp; }
	       string& operator = (const string &);
	       int operator == (const string &) const;
	       int operator != (const string &) const;
	       int operator <= (const string &) const;
	       int operator >= (const string &) const;
	       int operator < (const string &) const;
	       int operator > (const string &) const;
	       char& operator [] (int i) {
		     return (i >= 0 && i < size) ? sp[i] : (error_index(), sp[size]);
	       }
	       char operator [] (int i) const {
		     return (i >= 0 && i < size) ? sp[i] : (error_index(), sp[size]);
	       }
	       string& operator += (const string& x);
	       string operator + (const string& x) const;
	       int length(void) const { return size; }
	       friend ostream& operator << (ostream& os, const string &x);
	       friend istream& operator >> (istream& is, string &x);
protected:
	       int size;
	       char *sp;

	       char error_index(void) const;
};

#endif