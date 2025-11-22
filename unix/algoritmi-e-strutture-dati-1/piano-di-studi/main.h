/*
 * File : main.h
 *
 * Contiene le voci dei menu del programma principale e i prototipi
 * delle procedure del programma principale.
 */

#ifndef _MAIN_H
#define _MAIN_H

#include "LEDA/string.h"

string voci_principali[] = {
			     "Crea piano di studio",
			     "Visualizza piano di studi ordinato",
			     "Esci dal programma"
			   };

string indirizzi_esami[] = { "Reti", "Modelli", "Sistemi informativi" };

void Presentazione(void);
void SchermataPrincipale(void);
void PianoStudioAutomatico(void);
void OrdinamentoPianoStudio(void);
void OrdinamentoPianoStudio(const string &file_piano);

#endif