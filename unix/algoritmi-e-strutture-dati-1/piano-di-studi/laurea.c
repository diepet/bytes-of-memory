/*
 * File : Laurea.C
 * 
 * Implementa i metodi della classe Laurea dichiarata in Laurea.h
 *
 */

#include <assert.h>
#include <string.h>
#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include <time.h>

#include "grafica.h"
#include "Hash_T.h"
#include "Esame.h"
#include "Laurea.h"
#include "TOPSORT.h"
#include <LEDA/string.h>

// Costruttore : vengono passati il nome del file contenente gli esami con 
// le rispettive propeudicita', il nome del file contente gli indirizzi con
// i rispettivi esami fondamentali, di indirizzo e complementari e il numero
// di esami per conseguire alla laurea.
Laurea::Laurea(const string & es, const string & ind, short n, short m) :ht(), 
               n_laurea(n), file_esami(es), file_indirizzi(ind), n_anni(m) 
{ 
   n_esami = NumeroEsami();
   LetturaFile();
}               

// Costruttore orientato agli oggetti
Laurea::Laurea(const Laurea &L) : ht(L.ht), n_esami(L.n_esami), 
                                  n_laurea(L.n_laurea),
                                  n_anni(L.n_anni),
                                  file_esami(L.file_esami), 
                                  file_indirizzi(L.file_indirizzi)
{
       
}

// Restituisce un vettore di stringhe contenenti i nomi degli esami del 
// corso di laurea
string* Laurea::ListaEsami(void) const
{
   int i;
   string *s = new string[n_esami];
   assert(s);

   for(int i=0; i<n_esami; i++) 
      s[i] = ht[i].LeggiNome();

   return s;
}

// Crea un piano di studio corretto.
// Alla funzione vengono passati l'indirizzo del piano di studio, un vettore
// di oggetti Esame contenenti le scelte dell'utente, la dimensione di questo
// vettore e il file in cui salvare il piano di studi
// La funzione restituisce una vettore di stringhe contente il piano di studio
// corretto, se la funzione non puo' generare un piano di studio corretto
// restituisce 0.
string* Laurea::CreaPiano(const string& indirizzo, const Esame *scelta,int dim,
                          const string& file_piano) const
{
   HashTable fondamentali, indirizzi, complementari;
   int num_fond, num_ind, num_comp, n, d;
   int i, j, k, ris;
   Esame *piano = new Esame[n_laurea];   

   assert(piano);

   srand((int) time(NULL));
   n = ContaEsamiIndirizzo(indirizzo, d, num_fond, num_ind, num_comp);

   if(n == 0) {
       cerr << endl << "Il file " << file_indirizzi << " e' errato" << endl;
       exit(-1);
   }
   
   fondamentali.Init_Hash(num_fond, LinearProbing);
   indirizzi.Init_Hash(num_ind, LinearProbing);
   complementari.Init_Hash(num_comp, LinearProbing);
   
   InserisciEsamiIndirizzo(indirizzo, fondamentali, indirizzi, complementari);
 
   for(j=0; j<dim; j++) {
     if ((ris = fondamentali.Search(scelta[j].LeggiNome())) == -1)
       if (( ris = indirizzi.Search(scelta[j].LeggiNome())) == -1) 
	 if ((ris = complementari.Search(scelta[j].LeggiNome())) == -1) {  
              delete [] piano;
	      return 0;  
	 }
	 else { 
	      piano[j]=complementari[ris];
	      complementari[ris] = DELETED;
	 }
       else {
	 piano[j]=indirizzi[ris];
	 d--;
	 indirizzi[ris] = DELETED;
       } 
     else {
       piano[j]=fondamentali[ris];
       fondamentali[ris] = DELETED;
     }
   }
        
   for(i=0 ; i<num_fond; i++) 
       if (fondamentali[i] != DELETED)
           piano[j++] = fondamentali[i];
    
   for(i=0; i<d; i++) {
     do {
          k = rand() % num_ind;
        }  while(indirizzi[k] == DELETED);
     piano[j++] = indirizzi[k];
     indirizzi[k] = DELETED;  
       
   }
   
   for(i=0; i<(n_laurea - num_fond - d); i++) {
       do {
          k = (rand() % num_comp);
	} while(complementari[k] == DELETED);
       piano[j++] = complementari[k];
       complementari[k] = DELETED;
     }                 
   
   ofstream wf(file_piano, ios::out);
   string *str_piano = new string[n_laurea];

   for(i=0; i<n_laurea; i++) {
      str_piano[i] = piano[i].LeggiNome();
      wf << piano[i].LeggiNome() << endl;
    }
   wf.close(); 
   delete [] piano;
   return str_piano; 
}

// Ordina il piano di studi 
// Prima la funzione crea il grafo delle propeudicita', quindi viene eseguito
// il topological sort sul grafo. La funzione restituisce un vettore di
// stringhe contenente il piano ordinato sia in base alle propeudicita' e sia
// in base all'anno.
string* Laurea::OrdinaPiano(const string &File_Piano) const
{
  graph G;
  node **na;
  node_map<Esame> nmap(G);
  char nomesame[128]; 
  HashTable es_pia(n_laurea, LinearProbing);
  int pos = 0;
  int pos_ht; 

  ifstream rf(File_Piano, ios::in);
  if (!rf) return 0;

  na = new node*[n_laurea];
  assert(na);

  // crea i vertici del grafo, il vettore di puntatori ai vertici del grafo
  // e la mappa dei nodi
  while(rf && rf.getline(nomesame, 128)){
     Esame Esa(nomesame);
     es_pia.Insert(Esa);
     pos = es_pia.Search(nomesame);
     na[pos] = new node;
     *na[pos] = G.new_node();
     pos_ht = ht.Search(nomesame);
     if(pos_ht == -1) {
       cls();
       buff();
       cerr << "L'esame : [" << nomesame << "] non e' presente nel file degli esami" << endl;
       return 0;
     }
     nmap[*na[pos]] = ht[pos_ht];  
  }
  rf.close();

  int i, pos_prop, indice;
  Esame a;  
  node u;  

  // crea gli archi del grafo
  forall_nodes (u, G) {
      a = nmap[u];
      pos = ht.Search(a.LeggiNome());
      for(i=0; i<ht[pos].n; i++) {
         pos_prop = ht[pos].prop[i];
         indice = es_pia.Search(ht[pos_prop].LeggiNome());    
         G.new_edge(*na[indice], u);
      }
   }

   // Topological Sort sul grafo
   Esame *L = TOP_SORT(G, nmap, n_anni);
   
   string *ordinato = new string[n_laurea];
   assert(ordinato);
   
   for(i=0; i<n_laurea; i++) 
     ordinato[i] = L[i].LeggiNome();    

   return ordinato;
}

// Restituisce il numero di esami memorizzati nel file corrispondente
int Laurea::NumeroEsami(void) const
{
   ifstream rf(file_esami, ios::in);
   char ch;
   int n = 0;

   while(rf && rf >> ch) {
       if(ch == '[') n++;
   }

   rf.close();
   return n;
}

// Legge il file degli esami alla creazione di un oggetto Laurea, 
// inizializzando la tabella hash della classe contentente gli esami, e
// per ogni esame le loro propeudicita'.
void Laurea::LetturaFile(void)
{
   char ch;
   char buffer[128],nome_es[128];
   int anno;
   int n = NumeroEsami();
   int i, j;

   ht.Init_Hash(n, LinearProbing);
   ifstream rf(file_esami, ios::in);

   // inserisce gli esami nella tabella 
   while(rf && rf >> ch) {
     if(ch == '[') {
       rf.getline(buffer, 128, ']');
       rf >> anno;
       Esame k(buffer, anno);
       i = ht.Insert(k);
     }
   }
   rf.close(); 

   // costruisce le propeudicita' nella tabella hash
   char nome[128];
   rf.open(file_esami, ios::in);
   while(rf && rf >> ch) {
       if(ch == '[') {
          rf.getline(nome, 128, ']');
          rf.getline(buffer, 128);
          i = ht.Search(nome);
       } else if(ch != '\n') {
	    rf.putback(ch);
            rf.getline(buffer, 128);
            j = ht.Search(buffer);
            ht[i].AggiungiPropeudicita(j);
       }
   }
   rf.close();
}

// Conta il numero di esami fondamentali, specifici per indirizzo e 
// complementari dell'indirizzo specificato. La funzione restituisce 
// la somma totale di questi esami.
int Laurea::ContaEsamiIndirizzo(const string &indirizzo, int &d, int &nf, 
                                int &ni, int &nc) const
{
  ifstream rf(file_indirizzi, ios::in);
  char ch;
  char buffer[128];

  nf = ni = nc = 0;
    
  while(rf && rf >> ch) 
       if(ch == '[') {
            rf.getline(buffer, 128, ']');
            if(strcmp(buffer, indirizzo) == 0) break;
       }
  if(!rf) {
      cerr << "Indirizzo " << indirizzo << " non esistente !!!" << endl;
      return 0;
  }
  
  while(rf && rf >> ch) 
       if(ch == '#') {
            rf.getline(buffer, 128, '#');
            if(strcmp(buffer, "Fondamentali") == 0) break;
        }
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Fondamentali#" << endl;
      return 0;
  }          
  
  while(rf && rf >> ch)
     if(ch == '-') nf++;
     else if(ch == '#') break;
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano gli esami #Indirizzo# e #Complementari#" << endl;
      return 0;
  }
   
  rf.getline(buffer, 128, '#');
  if(strcmp(buffer, "Indirizzo") != 0) { 
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano gli esami #Indirizzo#" << endl;
      return 0;
  }

  rf >> d;
  if(d <= 0) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Errore limite numero esami di indirizzo !\n" << endl;
      return 0;
  } 

  while(rf && rf >> ch)
     if(ch == '-') ni++;
     else if(ch == '#') break;
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Complementari#" << endl;
      return 0;
  }  

  rf.getline(buffer, 128, '#');
  if(strcmp(buffer, "Complementari") != 0) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Complementari#" << endl;
      return 0;
  }
  while(rf && rf >> ch)
     if(ch == '-') nc++;
     else if(ch == '[') break;

  rf.close();
  
  if(ni < d) {
    cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
         << endl;
    cerr << "Esami di indirizzo troppo pochi" << endl;
    return 0;
  }
   
  if(nf + ni + nc < n_laurea) {
    cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
         << endl;
    cerr << "Il totale degli esami e' troppo piccolo, almeno" << n_laurea 
         << endl;
    return 0;
  }
 
  return nf + ni + nc;
}

// Inserisce in 3 tabelle hash rispettivamente gli esami fondamentali, 
// specifici per indirizzo e complementari dell' indirizzo specificato 
void Laurea::InserisciEsamiIndirizzo(const string &indirizzo, HashTable &f,
                                     HashTable &i, HashTable &c) const
{
  ifstream rf(file_indirizzi, ios::in);
  char ch;
  char buffer[128];

  while(rf && rf >> ch) 
       if(ch == '[') {
            rf.getline(buffer, 128, ']');
            if(strcmp(buffer, indirizzo) == 0) break;
       }
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Indirizzo non esistente !!!" << endl;
      exit(-1);
  }
  
  while(rf && rf >> ch) 
       if(ch == '#') {
            rf.getline(buffer, 128, '#');
            if(strcmp(buffer, "Fondamentali") == 0) break;
        }
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Fondamentali#" << indirizzo << endl;
      exit(-1);
  }          
  
  while(rf && rf >> ch)
     if(ch == '-') {
          rf.getline(buffer, 128);
          f.Insert(buffer);
     } else if(ch == '#') break;
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Fondamentali# e #Indirizzo#" << endl;
      exit(-1);
  }
   
  rf.getline(buffer, 128, '#');
  if(strcmp(buffer, "Indirizzo") != 0) { 
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano gli #Indirizzo#" << endl;
      exit(-1);
  }

  int d;
  rf >> d;

  while(rf && rf >> ch)
     if(ch == '-') {
          rf.getline(buffer, 128);
          i.Insert(buffer);
     } else if(ch == '#') break;
  if(!rf) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Complementari#" << endl;
      exit(-1);
  }  

  rf.getline(buffer, 128, '#');
  if(strcmp(buffer, "Complementari") != 0) {
      cerr << "File : " << file_indirizzi << " - Indirizzo : " << indirizzo
           << endl;
      cerr << "Mancano i #Complementari#" << endl;
      exit(-1);
  }
  while(rf && rf >> ch)
     if(ch == '-') {
           rf.getline(buffer, 128);
           c.Insert(buffer);
     }  else if(ch == '[') break;
}

























