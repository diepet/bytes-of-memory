/*
 * File : Esame.h
 *
 * Questa interfaccia permette di definire oggetti della classe Esame.
 * La classe Esame contiene le informazioni necessarie per gestire degli 
 * esami.
 * La classe ha una classe Laurea come amica, questa classe e' la classe che
 * si occupera della gestione di un corso di laurea. 
 */

#ifndef _ESAME_H
#define _ESAME_H

// Indica il numero massimo di propeudicita' di un esame
const int MAX_PROPEUDICITA = 4;
// Indica la lunghezza massima del nome di un esame
const int MAX_NOME_ESAME = 80;

class Laurea;

class Esame {
              friend class Laurea;   
public:
              /* METODI DI GESTIONE */
	      Esame(void);
	      Esame(const char *s, short a = 0);
	      Esame(const Esame& x);
	      Esame& operator = (const Esame &x);
              Esame& operator = (const char *s);
              /* METODI DI ACCESSO */
	      int operator == (const Esame &x) const;
	      int operator != (const Esame &x) const;
	      friend ostream& operator << (ostream &os, const Esame &es); 
              const char *LeggiNome(void) const { return nome; }
	      int LeggiAnno(void) const { return anno; }
	      Esame& AggiungiPropeudicita(int x);
	      Esame& ScriviNome(char *s);
	      Esame& ScriviAnno(short a);
	      int NumeroPropeudicita(void) const { return n; }
private:
              /* MEMBRI */
	      char nome[MAX_NOME_ESAME];  // nome dell'esame
	      short anno;                 // anno dell'esame
	      int prop[MAX_PROPEUDICITA]; // propedicita' dell'esame
	      int n;                      // numero delle propeudicita'
};

#endif
