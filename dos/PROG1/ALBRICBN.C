/* 5.7 Alberi di ricerca binari */

#include <stdio.h>

#define IS_FULL(ptr) (!(ptr))
#define CONFRONTA(x,y) ((x < y) ? -1 : ((x == y) ? 0 : 1))

typedef struct nodo *tree_pointer;
typedef struct nodo {
	       int dati;
	       tree_pointer figlio_sinistro, figlio_destro;
	} nodo2;


tree_pointer ricerca(tree_pointer radice, int chiave);
tree_pointer ricerca2(tree_pointer tree, int chiave);
void insert_nodo(tree_pointer *nodo, int num);

tree_pointer ricerca_modificata(tree_pointer tree, int chiave);
void insert_nodo_ric(tree_pointer *nodo, int num);
void cancella(tree_pointer *ptr, int num);

void inorder(tree_pointer ptr)
{
/* attraversamento inorder dell'albero */
   if(ptr) {
       inorder(ptr->figlio_sinistro);
       printf("%d ", ptr->dati);
       inorder(ptr->figlio_destro);
   }
}
void main()
{
   /* prova funzioni */
   tree_pointer ptr = NULL;

   insert_nodo(&ptr, 5);
   insert_nodo(&ptr, 50);
   insert_nodo(&ptr, 35);
   insert_nodo(&ptr, 25);
   insert_nodo(&ptr, 75);
   insert_nodo(&ptr, 65);
   insert_nodo(&ptr, 55);

   printf("\n\n");
   inorder(ptr);

   if(ricerca(ptr, 25))
      printf("\nIl numero Š presente\n");
   else
      printf("\nIl numero non Š presente\n");
   if(ricerca2(ptr, 15))
      printf("\nIl numero Š presente\n");
   else
      printf("\nIl numero non Š presente\n");
}

tree_pointer ricerca(tree_pointer radice, int chiave)
{
/* fornisce un puntatore al nodo che contiene chiave;
   se tale nodo non esiste, fornisce NULL */
   if(!radice) return(NULL);
   if(chiave == radice->dati) return(radice);
   if(chiave < radice->dati)
      return(ricerca(radice->figlio_sinistro, chiave));
   return(ricerca(radice->figlio_destro, chiave));
}

tree_pointer ricerca2(tree_pointer tree, int chiave)
{
/* fornisce un puntatore al nodo che contiene chiave;
   se tale nodo non esiste, fornisce NULL */
   while(tree) {
      if(chiave == tree->dati) return(tree);
      if(chiave < tree->dati)
	 tree = tree->figlio_sinistro;
      else
	 tree = tree->figlio_destro;
   }
   return(NULL);
}

void insert_nodo(tree_pointer *nodo, int num)
{
/* se num Š nell'albero puntato da nodo, non fa nulla
   altrimenti aggiungi un nuovo nodo con dati = num */
   tree_pointer ptr, temp = ricerca_modificata(*nodo, num);

   if(temp || !(*nodo)) {
       /* num non Š nell'albero */
       ptr = (tree_pointer) malloc(sizeof(nodo2));
       if(IS_FULL(ptr)) {
	  fprintf(stderr, "La memoria Š piena\n");
	  exit(1);
       }
       ptr->dati = num;
       ptr->figlio_sinistro = ptr->figlio_destro = NULL;
       if(*nodo)   /* inserimento come figlio di temp */
	   if(num < temp->dati) temp->figlio_sinistro = ptr;
	   else  temp->figlio_destro = ptr;
       else
	  *nodo = ptr;
   }
}

/* ESERCIZIO n.2 */
tree_pointer ricerca_modificata(tree_pointer tree, int chiave)
{
/* cerca chiave nell'albero puntato da ptr. Se chiave esiste oppure
   l'albero Š vuoto restituisce NULL, se non Š presente restituisce
   il puntatore all'ultimo nodo visitato. */
   tree_pointer temp;

   if(!tree) return(NULL);
   while(tree) {
      if(chiave == tree->dati) return(NULL);
      temp = tree;
      if(chiave < tree->dati)
	 tree = tree->figlio_sinistro;
      else
	 tree = tree->figlio_destro;
   }
   return(temp);
}

/* ESERCIZIO n.3 */
void insert_nodo_ric(tree_pointer *nodo, int num)
{
/* versione ricorsiva della funzione insert_nodo */
   tree_pointer ptr;

   ptr = (tree_pointer) malloc(sizeof(nodo2));   /* creazione nuovo nodo */
   if(IS_FULL(ptr)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }
   ptr->dati = num;
   ptr->figlio_sinistro = ptr->figlio_destro = NULL;

   if(!(*nodo)) {     /* se l'albero Š vuoto */
       *nodo = ptr;
       return;
   }

   switch(CONFRONTA(num, (*nodo)->dati)) {
	case -1 : /* num < (*nodo)->dati */
		  if(!((*nodo)->figlio_sinistro))
		     (*nodo)->figlio_sinistro = ptr;
		  else {
		     free(ptr);  /* cancella nodo creato */
		     insert_nodo_ric(&((*nodo)->figlio_sinistro), num);
		  }
		  break;
	case  0 : /* num == (*nodo)->dati */
		  free(ptr);   /* cancella nodo creato */
		  return;
	case  1 : /* num > (*nodo)->dati */
		  if(!((*nodo)->figlio_destro))
		     (*nodo)->figlio_destro = ptr;
		  else {
		     free(ptr);  /* cancella nodo creato */
		     insert_nodo_ric(&((*nodo)->figlio_destro), num);
		  }

   }
}

/* ESERCIZIO n.4 */
void cancella(tree_pointer *ptr, int num)
{
/* cancella num dall'albero di ricerca binaria */
/*
    list_pointer temp, trail = *ptr, del = ricerca2(*ptr, num);

    temp = *ptr;
    while(temp) {
      trail = temp;
      if(chiave == temp->dati) break;
      if(chiave < temp->dati)
	 temp = temp->figlio_sinistro;
      else
	 temp = temp->figlio_destro;
   }

    if(del) {
       temp = del->figlio_sinistro;
       while(temp) temp = temp->figlio_destro;
       del->dati = temp->dati;

*/
}