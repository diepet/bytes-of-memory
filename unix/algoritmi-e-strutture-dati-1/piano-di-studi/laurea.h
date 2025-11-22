/*
 * File : Laurea.h
 *
 * Questa interfaccia permette di definire un oggetto della classe Laurea.
 * La classe Laurea permette di creare e ordinare piani di studio.
 * L'elenco degli esami con le rispettive propeudicita' e l'elenco degli 
 * indirizzi con i rispetti esami fondamentali, di indirizzo e complementari
 * del corso di laurea sono contenuti in due file da passare all'oggetto
 * Laurea. I nome dei file di default sono rispettivamente ESAMI e INDIRIZZI 
 */

#ifndef _LAUREA_H
#define _LAUREA_H

#include "Hash_T.h"
#include "Esame.h"

// Costante che indica il numero di esami massimo per raggiungere la laurea
const short N_LAUREA_DEFAULT = 24;
const short N_ANNI_DEFAULT = 5;

class Laurea {
public:
       /* METODI DI GESTIONE */
       Laurea(const string & = "ESAMI", const string & = "INDIRIZZI", 
              short n = N_LAUREA_DEFAULT, short m = N_ANNI_DEFAULT);
        Laurea(const Laurea&);
       ~Laurea(){ }

       /* METODI DI ACCESSO */
       short EsamiTotali(void) const { return n_esami; }
       short EsamiLaurea(void) const { return n_laurea; }
       string* ListaEsami(void) const;

       /* METODI DI REALIZZAZIONE */
       string* CreaPiano(const string &, const Esame *, int, 
                         const string & = "PIANO.TMP") const;

       string* OrdinaPiano(const string & = "PIANO.TMP") const;
private:
       /* MEMBRI */
       HashTable ht;
       short n_esami; 
       short n_laurea;
       short n_anni;
       string file_esami;
       string file_indirizzi;
       
       /* METODI DI SUPPORTO */
       int NumeroEsami(void) const;       
       void LetturaFile(void);
       int ContaEsamiIndirizzo(const string &indirizzo, int &d, int &nf, 
                               int &ni, int &nc) const;
       void InserisciEsamiIndirizzo(const string &indirizzo, HashTable &f,
                                    HashTable &i, HashTable &c) const;
};
	 

#endif



