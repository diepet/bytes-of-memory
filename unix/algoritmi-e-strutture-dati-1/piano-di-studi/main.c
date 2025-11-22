/*
 * File : main.C
 *
 * Contiene gli oggetti e le funzioni del programma principale, oltre
 * alla funzione main per la partenza del programma.
 *
 *                        PIANO DI STUDIO AUTOMATICO
 *
 *        PROGETTO DI LABORATORIO DI ALGORITMI E STRUTTURE DATI i
 *
 *                             ANNO 1997/98
 *
 *              REALIZZATO DA : Dito Mauro - Mat. 56/00492
 * 				Monaco Alessandro - Mat. 56/01014
 * 				Pettisani Diego - Mat. 56/100142
 *
 * Professore : Vincenzo Auletta
 */

#include <iostream.h>
#include <fstream.h>
#include <assert.h>

#include "Esame.h"
#include "Hash_T.h"
#include "Laurea.h"
#include "TOPSORT.h"
#include "grafica.h"
#include "Menu.h"
#include "main.h"
#include <LEDA/string.h>

Laurea L;

void main(void)
{
    Presentazione();
    for(;;) SchermataPrincipale();
}

// Presentazione del programma
void Presentazione(void)
{
    cls();
    gotoxy(26, 4);
    neretto();
    cout << "PIANO DI STUDIO AUTOMATICO" << endl;
    gotoxy(11, 6);
    normale();
    cout << "Progetto di Laboratorio di Algoritmi e Strutture Dati I" << endl;
    gotoxy(31, 8);
    cout << "Anno 1997/98" << endl;
    gotoxy(30, 10);
    cout << "Realizzato da:" << endl;
    sottolineato();
    gotoxy(24, 12);
    cout << "Dito Mauro : mat. 56/00492" << endl;    
    gotoxy(20, 13);
    cout << "Monaco Alessandro : mat. 56/01014" << endl;    
    gotoxy(21, 14);
    cout << "Pettisani Diego : mat. 56/100142" << endl;
    normale();
    gotoxy(23, 16);
    cout << "Professore : Vincenzo Auletta" << endl;
    lampeggia();
    gotoxy(1, 24);
    cout << "Premi invio per continuare" << flush;
    no_cursore();
    cin.get();
    cursore();
    normale();
}

// Visualizza il menu principale del programma
void SchermataPrincipale(void)
{
    cls();
    Menu m(18, 7, 62, 18, "PIANO DI STUDIO AUTOMATICO", voci_principali, 3,
	   TRUE);
    m.StampaVociNumerate(2);
    switch(m.FaiScelta("Scelga un opzione : ")) {
       case 1 : PianoStudioAutomatico();
		break;
       case 2 : OrdinamentoPianoStudio();
		break;
       case 3 : cls();
		exit(0);
    }
}

// Procedura che crea un piano di studi automatico
void PianoStudioAutomatico(void)
{
     cls();
     string *esami = L.ListaEsami();
     Menu m(2, 2, 78, 23, "PIANO DI STUDI AUTOMATIZZATO", esami, 
            L.EsamiTotali(), TRUE);
     Menu mi(10, 5, 70, 16, "LISTA DEGLI INDIRIZZI", indirizzi_esami, 3, TRUE);
     string nome_file;
     int n = L.EsamiTotali();
     int n_sel;
     bool *selezionati;

     mi.StampaVociNumerate(2);
     int i_indirizzo = mi.FaiScelta("Scelga l'indirizzo a cui vuole iscriversi : ");
     mi.Cancella();

     m.Messaggio("Digiti il nome del file in cui salvare il piano : ");

     nome_file = GetFile(52, 22, 16);

     if(nome_file[0] == '\0') nome_file = "PIANO.TMP";

     selezionati = m.SelezionaVoci(L.EsamiLaurea(), n_sel);
     Esame *esami_scelti = new Esame[n_sel];

     int i, j = 0;
     for(j=0, i=0; j<n_sel && i<L.EsamiTotali(); i++)
	 if(selezionati[i])
            esami_scelti[j++] = esami[i];         

     string *piano;
     piano = L.CreaPiano(indirizzi_esami[i_indirizzo - 1], esami_scelti, 
                         n_sel, nome_file);
     cls();

     if(piano) { 
	  Menu mp(2, 2, 78, 23, "PIANO DI STUDI ELABORATO", piano,
		 L.EsamiLaurea(), TRUE);
	  mp.ElencaVoci();

          char ch;
	  do {
               mp.Messaggio("Desidera visionare il piano ordinato (S/N) ? : ");
               cin >> ch;
               if(ch == 's' || ch == 'S') {
                   OrdinamentoPianoStudio(nome_file);
	       }
	     } while (ch != 's' && ch != 'S' && ch != 'n' && ch != 'N');
          delete [] piano;
     } else {
          m.Visualizza();
          m.Messaggio("Gli esami che ha scelto non appartengono all'indirizzo desiderato");
          cin.get();
     } 
     delete [] esami_scelti;
     delete [] selezionati;
     delete [] esami;
}

// Procedura che chiede un file in cui e' contenuto un piano di studio e
// lo ordina
void OrdinamentoPianoStudio(void)
{
     cls();
     Menu m(2, 2, 78, 23, "ORDINA PIANO DI STUDIO", 0, 0, TRUE);
     string file_piano;
     m.Messaggio("Inserisca il nome del file in cui e' contenuto il piano : ");
     file_piano = GetFile(60, 77, 16);
     ifstream rf(file_piano, ios::in);
     if(!rf) {
	  m.Messaggio("File non esistente !");
	  cin.get(); cin.get();
     } else {
	  OrdinamentoPianoStudio(file_piano);
	  rf.close();
     }
}


// Procedura che ordina il piano di studi contenuto nel file file_piano
void OrdinamentoPianoStudio(const string &file_piano)
{
     cls();
     
     string *esami = L.OrdinaPiano(file_piano);    
     if(esami == 0) {
        cerr << "Errore di riscontro dei nomi degli esame del piano" << endl; 
        cerr << "Controllare bene la trascrizione dal file degli" << endl;
        cerr << "indirizzi al file degli esami" << endl;
        cin.get(); cin.get();
     } else {
        Menu m(2, 2, 78, 23, "ORDINA PIANO DI STUDIO", esami,  
               L.EsamiLaurea(), TRUE);
        cin.get();
        m.ElencaVoci();
	delete [] esami;
    }                 
}



