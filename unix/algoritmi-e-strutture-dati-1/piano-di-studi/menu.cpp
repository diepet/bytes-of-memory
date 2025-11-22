/*
 * File : Menu.C
 *
 * Implementazioni dei metodi della classe Menu definita in Menu.h
 *
 */

#include <assert.h>
#include <iostream.h>
#include <ctype.h>
#include <stdlib.h>
#include "LEDA/string.h"
#include "grafica.h"
#include "Menu.h"

// Costruttore del menu
Menu::Menu(short c_x1, short c_y1, short c_x2, short c_y2, string tit,
	   string *a, int n, bool v) : x1(c_x1), y1(c_y1), x2(c_x2),
				       y2(c_y2), titolo(tit), n_voci(n),
				       visibile(v)
{
   voci = new string[n];
   assert(voci);
   for(int i=0; i<n; i++)  voci[i] = a[i];

   if(x1 > x2) {
     int temp = x1;
     x1 = x2;
     x2 = temp;
   }

   if(y1 > y2) {
     int temp = y1;
     y1 = y2;
     y2 = temp;
   }
   if(x1 < X_MIN) x1 = X_MIN;
   if(x2 > X_MAX) x2 = X_MAX;
   if(y1 < Y_MIN) y1 = Y_MIN;
   if(y2 > Y_MAX) y2 = Y_MAX;
   if(visibile) Visualizza();
}

// Costruttore orientato agli oggetti della classe Menu
Menu::Menu(const Menu &m) : x1(m.x1), y1(m.y1), x2(m.x2), y2(m.y2),
			    titolo(m.titolo), n_voci(m.n_voci),
			    visibile(m.visibile)
{
   voci = new string[n_voci];
   assert(voci);
   for(int i=0; i<n_voci; i++)  voci[i] = m.voci[i];
}

// Inizializza i valori di un menu non inizializzato dal costruttore
// di default
Menu& Menu::Init(short c_x1, short c_y1, short c_x2, short c_y2, string tit,
		 string *a, int n, bool v)
{
   if(voci != 0) return *this;

   voci = new string[n];
   assert(voci);
   for(int i=0; i<n; i++)  voci[i] = a[i];

   n_voci = n;
   titolo = tit;
   visibile = v;

   if(c_x1 < c_x2) {
       x1 = c_x1;
       x2 = c_x2;
   } else {
       x2 = c_x1;
       x1 = c_x2;
   }
   if(c_y1 < c_y2) {
       y1 = c_y1;
       y2 = c_y2;
   } else {
       y2 = c_y1;
       y1 = c_y2;
   }
   if(x1 < X_MIN) x1 = X_MIN;
   if(x2 > X_MAX) x2 = X_MAX;
   if(y1 < Y_MIN) y1 = Y_MIN;
   if(y2 > Y_MAX) y2 = Y_MAX;

   if(visibile) Visualizza();

   return *this;
}

// Visualizza la finestra del menu
Menu& Menu::Visualizza(void)
{
   short i;

   if(voci == 0) return *this;

   visibile = TRUE;

   graphic_on();
   no_cursore();

   // bordo finestra
   gotoxy(x1, y1);
   cout << (char) 108;
   for(i=0; i<x2-x1-1; i++) cout << (char) 113;
   cout << (char) 107;
   for(i=0; i<=y2-y1-1; i++) {
       gotoxy(x2, y1 + 1 + i);
       cout << (char) 120;
   }
   gotoxy(x2, y2);
   cout << (char) 106;
   gotoxy(x1 + 1, y2);
   for(i=0; i<x2-x1-1; i++) cout << (char) 113;
   gotoxy(x1, y2);
   cout << (char) 109;
   for(i=0; i<y2-y1-1; i++) {
      gotoxy(x1, y1 + 1 + i);
      cout << (char) 120;
   }

   // linea superiore
   gotoxy(x1, y1 + 2);
   cout << (char) 116;
   for(i=0; i<x2-x1-1; i++) cout << (char) 113;
   cout << (char) 117;

   //linea inferiore
   gotoxy(x1, y2 - 2);
   cout << (char) 116;
   for(i=0; i<x2-x1-1; i++) cout << (char) 113;
   cout << (char) 117;

   cursore();
   graphic_off();   
 
   StampaTitolo();
   CancellaScritteInferiori();

   return *this;
}

// Cancella la finestra del menu
Menu& Menu::Cancella(void)
{
   int i;

   char *vuoto = new char[x2 - x1 + 3];
   assert(vuoto);

   visibile = FALSE;

   for(i=0; i<x2-x1+1; i++)  vuoto[i] = ' ';
   vuoto[i] = '\0';

   no_cursore();
   for(i=y1; i<=y2; i++) {
         gotoxy(x1, i);
         cout << vuoto << flush;
   }
   cursore();
 
   delete [] vuoto;

   return *this;
}

// Stampa un messaggio in fondo alla finestra del menu
const Menu& Menu::Messaggio(string msg) const
{
   int i;

   CancellaScritteInferiori();
   gotoxy(x1 + 2, y2 - 1);
   for(i=0; i<x2-x1-3 && msg[i] != '\0'; i++) {
      cout << msg[i];
   }
   cout << flush;
   return *this;
}

// Chiede di selezionare una delle voci del menu, visualizzando
// il messaggio contenuto in msg
int Menu::FaiScelta(string msg) const
{
   int n;

   do {
	Messaggio(msg);
	n = GetInteger(x1 + 2 + msg.length(), y2 - 1);
   } while(n < 1 || n > n_voci);

   cout << flush;

   return n;
}

// Visualizza le voci del menu numerandole, alla funzione viene passato
// lo spazio tra una voce e l'altra
const Menu& Menu::StampaVociNumerate(unsigned int spazio) const
{
   int i, j;

   for(i=0; i<n_voci; i++) {
      if(y1 + 3 + i * spazio >= y2 - 2) break;
      gotoxy(x1 + 2, y1 + 3 + i * spazio);
      cout << i + 1 << ". ";
      for(j=0; j<x2-x1-6 && voci[i][j] != '\0'; j++) {
	 cout << voci[i][j];
      }
      cout << flush;
   }
   return *this;
}

// Visualizza tutte le voci del menu
const Menu& Menu::ElencaVoci(void) const
{
   int n_visibili = y2 - y1 - 5;

   no_buff();
   no_cursore();

   if(n_voci <= n_visibili) {
        StampaVoci(0, n_voci - 1);
        Messaggio("Premi un tasto per continuare");
        cin.get();
   } else {
       int start = 0;
       char ch;      
       bool exit = FALSE;

       CancellaScritte();
       if(start + n_visibili < n_voci)
	  StampaVoci(start, start + n_visibili);
       else
	  StampaVoci(start, n_voci - 1);
       while(!exit) {
	   Messaggio("A)vanti - I)ndietro - E)sci");
	   ch = cin.get();
	   switch(ch) {
	       case 'a' :
	       case 'A' : start += n_visibili;
			  if(start >= n_voci) start -= n_visibili;
			  else {
			     CancellaScritte();
			     if(start + n_visibili < n_voci)
				StampaVoci(start, start + n_visibili);
			     else
				StampaVoci(start, n_voci - 1);
			  }
			  break;
	       case 'i' :
	       case 'I' : start -= n_visibili;
			  if(start < 0) start += n_visibili;
			  else {
			     CancellaScritte();
			     if(start + n_visibili < n_voci)
				StampaVoci(start, start + n_visibili);
			     else
				StampaVoci(start, n_voci - 1);
			  }
			  break;
	       case 'e' : 
               case 'E' : exit = TRUE;
	   }
       }
   }                        
                          

   buff();
   cursore();

   return *this;
}

// La funzione permette all'utente di selezionare al massimo max voci del
// del menu. Questa restituisce un vettore di valori booleani grande quanto
// il numero di voci, che indichera' le voci selezionate. La variabile n_sel
// passata per riferimento conterr… il numero di voci selezionate
bool *Menu::SelezionaVoci(int max, int &n_sel) const
{
   if(!visibile) return 0;
   int n_visibili = y2 - y1 - 5;
   int i, pos;
   char ch;

   bool *select = new bool[n_voci];
   assert(select);

   for(i=0; i<n_voci; i++) select[i] = FALSE;

   int start = 0;
   n_sel = 0;
   bool exit = FALSE;
       
   no_buff();
   no_cursore();
   
   CancellaScritte();
   if(start + n_visibili < n_voci) 
       StampaVociNumerate(start, start + n_visibili, select);
   else
       StampaVociNumerate(start, n_voci - 1, select);
           
   while(!exit) {
           Messaggio("A)vanti I)ndietro S)cegli E)sci");
	   ch = cin.get();
           switch(ch) {
               case 'a' :
	       case 'A' : start += n_visibili;
                          if(start >= n_voci) start -= n_visibili;            
                          else {
                             CancellaScritte();
                             if(start + n_visibili < n_voci) 
                             StampaVociNumerate(start, start + n_visibili, 
                                                select);
                             else
                             StampaVociNumerate(start, n_voci - 1, select);
			  }
                          break;               
               case 'i' :
               case 'I' : start -= n_visibili;
                          if(start < 0) start += n_visibili;
                          else {
                             CancellaScritte();
                             if(start + n_visibili < n_voci) 
			     StampaVociNumerate(start, start + n_visibili,
                                                select);
                             else
			     StampaVociNumerate(start, n_voci - 1, select);
			  }                          break;
	       case 's' :
	       case 'S' : cursore();
                          buff();
                          pos = FaiScelta("Scegli una voce :");
                          if(select[pos-1] == FALSE) 
                              if(n_sel != max) {
                                 select[pos-1] = TRUE;
				 n_sel++;
                              } else {
                                 Messaggio("Scelte massime raggiunte");
                                 cin.get(); cin.get();
			      }                                
                          else {
                             n_sel--; 
                             select[pos-1] = FALSE;
			  }
			  if(start + n_visibili < n_voci)
			     StampaVociNumerate(start, start + n_visibili,
                                                select);
                          else
                             StampaVociNumerate(start, n_voci - 1, select);
                          no_cursore();
                          no_buff();
			  break;
	       case 'e' : 
               case 'E' : exit = TRUE;
	   }
   }

   buff();
   cursore();

   return select;
}

// Stampa il titolo al centro dello schermo
void Menu::StampaTitolo(void) const
{
   int mezzo = (x2 - x1) / 2;
   int i;

   if(titolo.length() % 2 == 0) mezzo++;
   gotoxy(x1 + mezzo - (titolo.length() / 2), y1 + 1);
   for(i=0; i<titolo.length() && i<=x2-x1-2; i++) cout << titolo[i];
   cout << flush;
}

// Stampa le voci che vanno da inf a sup
void Menu::StampaVoci(int inf, int sup) const
{
   int i, j;
   int n = sup - inf + 1;

   if(!visibile) return;

   for(i=0; i<n; i++) {
      if(y1 + 3 + i >= y2 - 2) break;
      gotoxy(x1 + 2, y1 + 3 + i);
      for(j=0; j<x2-x1-3 && voci[inf+i][j] != '\0'; j++) {
	 cout << voci[inf+i][j];
      }
      cout << flush;
   }
}

// Stampa le voci che vanno da p ad r, evidenziando le parole selezionate
// indicate dal vettore di valori booleani sel
const Menu& Menu::StampaVociNumerate(int p, int r, bool *sel) const
{
   int i, j;
   int n = r - p + 1;

   for(i=0; i<n; i++) {
      if(sel[p+i]) inverso();
      else normale();

      if(y1 + 3 + i >= y2 - 2) break;
      gotoxy(x1 + 2, y1 + 3 + i);
      cout << p + i + 1 << ". ";
      for(j=0; j<x2-x1-6 && voci[p + i][j] != '\0'; j++) {
	 cout << voci[p + i][j];
      }
      cout << flush;
   }
   normale();
   return *this;
}

// Cancella le voci all'interno della finestra del menu
void Menu::CancellaScritte(void) const
{
   if(!visibile) return;
   int i;
   char *vuoto = new char[x2 - x1 - 1];
   assert(vuoto);
   for(i=0; i<x2-x1-2; i++) vuoto[i] = ' ';
   vuoto[i] = '\0';

   for(i=0; i<=y2-y1-6; i++) {
      gotoxy(x1 + 2, y1 + 3 + i);
      cout << vuoto << flush;
   }

   delete [] vuoto;
}

// Cancella le scritte che si trovano in fondo alla finestra del menu
void Menu::CancellaScritteInferiori(void) const
{
   if(!visibile) return;
   gotoxy(x1 + 2, y2 - 1);
   for(int i=0; i<x2 - x1 - 2; i++) cout << ' ';
   cout << flush;
}

// Restituisce un valore intero inserito da tastiera alla posizione x, y
// sullo schermo.
int GetInteger(int x, int y)
{
    char buffer[64];
    char ch;
    int i = 0;

    gotoxy(x, y);    
    no_buff();
    buffer[0] = '\0';
    for(;;) {
      do 
        ch = cin.get();
      while(!isdigit(ch) && ch != 13 && ch != 127);
         switch(ch) {
               case '0' :
               case '1' :
               case '2' :
               case '3' :
               case '4' :
               case '5' :
               case '6' :
               case '7' :
               case '8' :
               case '9' : buffer[i++] = ch;
                          buffer[i] = '\0';
                          gotoxy(x, y);
                          cout << buffer << flush;
                          break;
 	       case 127 : if(i > 0) {
                            buffer[i-1] = ' ';
                            gotoxy(x, y);
                            cout << buffer << flush;
                            buffer[--i] = '\0';
                            gotoxy(x, y);
                            cout << buffer << flush;
                          }
                          break;
                case 13 : buff();
                          return atoi(buffer);
	 }
     }   
}

// Restituisce una string senza spazi inserita da tastiera alla
// posizione x, y sullo schermo.
string GetFile(int x, int y, int max)
{
    char buffer[64];
    char ch;
    int i = 0;

    gotoxy(x, y);
    no_buff();
    buffer[0] = '\0';
    for(;;) {
      do
	ch = cin.get();
      while(isspace(ch) && ch != 13 && ch != 8);
	 switch(ch) {
	       case  8 : if(i > 0) {
			    buffer[i-1] = ' ';
			    gotoxy(x, y);
			    cout << buffer << flush;
			    buffer[--i] = '\0';
			    gotoxy(x, y);
			    cout << buffer << flush;
			  }
			  break;
		case 13 : buff();
			  return buffer;
		default : if(i < max) {
			     buffer[i++] = ch;
			     buffer[i] = '\0';
			     gotoxy(x, y);
			     cout << buffer << flush;
			  }
	 }
     }
}