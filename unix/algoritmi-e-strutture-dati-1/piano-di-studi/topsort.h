#ifndef _TOPSORT_H
#define _TOPSORT_H

#include "Esame.h"
#include <LEDA/list.h>

// Enumerazione che indica il colore di un vertice durante una visita DFS
enum visited { WHITE, GRAY, BLACK };

// Struttura contente tutte le informazioni necessarie per effettuare
// la visita DFS e l'ordinamento topologico
struct infonode {
  visited color;
  int discover;
  int finish;
};


/*
 * Esegue il counting sort su una lista concatenata di Esame.
 * L'ordinamento viene effetuato in base all'anno di ogni oggetto Esame
 * della lista.
 * Alla funzione vengono passati la lista di Esame, la dimensione della
 * lista e l'anno massimo a cui puo' appartenere un esame.
 */
Esame *counting_sort(list<Esame> &L, int n, int k);

/*
 * Esegue una visita DFS su un grafo G, la funzione crea anche una lista
 * concatenata di Esame che continene l'ordinamento topologico del grafo
 * in base alle propeudicita'.
 */
void DFS(const graph &G, list<Esame> &L, const node_map<Esame> &nmap);

/*
 * Funzione di appoggio per la DFS. 
 */
void DFS_VISIT (const node &u, node_map<infonode> &Vertice, int &time,
		list<Esame> &L, const node_map<Esame> &nmap);

/* 
 * La funzione restituisce un vettore di esami sia ordinato topologicamente
 * in base alle propeudicita' e sia ordinato in base all'anno di
 * appartenenza di un esame.
 */
Esame *TOP_SORT(const graph &G, const node_map<Esame> &nmap, int k);

#endif
