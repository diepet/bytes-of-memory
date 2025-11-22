#include <stdlib.h>
#include <assert.h>
#include <LEDA/graph.h>
#include <LEDA/list.h>
#include "TOPSORT.h"

// Esegue il counting sort su una lista concatenata di Esame.
// L'ordinamento viene effetuato in base all'anno di ogni oggetto Esame
// della lista.
// Alla funzione vengono passati la lista di Esame, la dimensione della
// lista e l'anno massimo a cui puo' appartenere un esame.
Esame *counting_sort(list<Esame> &L, int n, int k)
{
  int i;
  Esame *buffer = new Esame[n];
  assert(buffer);
  int *counter = new int[k];
  assert(counter);
  
  list_item it = L.first(); 
  
  for(i=0; i<k; i++)  counter[i] = 0;
  for(i=0; i<n; i++) {
    counter[L.contents(it).LeggiAnno()-1]++;
    it = L.succ(it);
  }
  for(i=1; i<k; i++)  counter[i] += counter[i-1];
  it = L.last();
  for(i=n-1; i>=0; i--) {
      buffer[--counter[(L.contents(it).LeggiAnno()-1)]] = L.contents(it);
      it = L.pred(it);
  }
  delete counter;
  return buffer;
}


// Esegue una visita DFS su un grafo G, la funzione crea anche una lista
// concatenata di Esame che continene l'ordinamento topologico del grafo
// in base alle propeudicita'.
void DFS(const graph &G, list<Esame> &L, const node_map<Esame> &nmap)
{
   int time = 0;
   node w;
   node_map<infonode> Vertice(G);

   forall_nodes(w, G) Vertice[w].color = WHITE;

   forall_nodes(w, G)
      if(Vertice[w].color == WHITE) DFS_VISIT(w, Vertice, time, L, nmap);

   return ;
}

// Funzione di appoggio per la DFS.
void DFS_VISIT(const node &u, node_map<infonode> &Vertice, int &time,
	       list<Esame> &L, const node_map<Esame> &nmap)
{
   node v;
   Vertice[u].color = GRAY;
   Vertice[u].discover = ++time;
   forall_adj_nodes(v, u)
      if(Vertice[v].color == WHITE) DFS_VISIT(v, Vertice, time, L, nmap);
      else  if(Vertice[v].color == GRAY) {
         cerr << "Grafo ciclico --> Il file contenente gli esami e' errato" 
              << endl;
         exit(-1);
      }
   Vertice[u].color = BLACK;
   Vertice[u].finish = ++time;
   L.push(nmap[u]);
}

// La funzione restituisce un vettore di esami sia ordinato topologicamente
// in base alle propeudicita' e sia ordinato in base all'anno di
// appartenenza di un esame.
Esame *TOP_SORT(const graph &G, const node_map<Esame> &nmap, int k)
{
    list<Esame> L;
    DFS(G, L, nmap);

    //ordina lista L con counting sort;

    return  counting_sort(L, 24, k);
}
