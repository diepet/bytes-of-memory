/* File : STRALBER.C
 * Struttura albero di ricerca binario tramato
 */

#include <stdio.h>

#define MAXINT      0xFFFF
#define CHIAVE_TESTA MAXINT

#define IS_FULL(ptr) (!(ptr))
#define CONFRONTA(x,y) ((x < y) ? -1 : ((x == y) ? 0 : 1))

typedef enum { FALSE, TRUE } bool;

typedef struct {
		 unsigned int chiave;
		 /* altri campi */
	       } elemento;

typedef struct albero_tramato *tramato_pointer;
typedef struct albero_tramato {
	       elemento dati;
	       tramato_pointer figlio_sinistro;
	       tramato_pointer figlio_destro;
	       char filo_sinistro : 4;
	       char filo_destro : 4;
	} albero_tramato;

tramato_pointer init(void);

tramato_pointer prein(tramato_pointer tree);
tramato_pointer succin(tramato_pointer tree);
void insert_sinistra(tramato_pointer padre, tramato_pointer figlio);
void insert_destra(tramato_pointer padre, tramato_pointer figlio);
void tinorder(tramato_pointer tree);

tramato_pointer ricerca(tramato_pointer tree, int chiave);
void insert_nodo(tramato_pointer tree, elemento item);
tramato_pointer ricerca_modificata(tramato_pointer tree, int chiave);
void cancella(tramato_pointer tree, int num);

void cancella_nodo01_sinistra(tramato_pointer padre, tramato_pointer figlio);
void cancella_nodo01_destra(tramato_pointer padre, tramato_pointer figlio);

void genera_albero(elemento lista[], int primo, int ultimo,
		   tramato_pointer tree);

void main()
{
   int i;
   elemento lista[4400];
   tramato_pointer testa;


   testa = init();
   for(i=0; i<4400; i++)
      lista[i].chiave = i;
   printf("\n");
   genera_albero(lista, 0, 4399, testa);
   tinorder(testa);
   if(ricerca(testa, 9)) printf("xxx");
}

tramato_pointer init(void)
{
    tramato_pointer testa;

    testa = (tramato_pointer) malloc(sizeof(albero_tramato));
    if(IS_FULL(testa)) {
	fprintf(stderr, "\nMemoria esaurita !\n");
	exit(1);
    }
    testa->figlio_sinistro = testa;
    testa->figlio_destro = testa;
    testa->filo_sinistro = TRUE;
    testa->filo_destro = FALSE;
    testa->dati.chiave = CHIAVE_TESTA;
    return(testa);
}

tramato_pointer prein(tramato_pointer tree)
{
/* trova il predecessore inorder di tree
   in un albero binario tramato */
   tramato_pointer temp = tree->figlio_sinistro;

   if(!tree->filo_sinistro)
     while(!temp->filo_destro)
       temp = temp->figlio_destro;
   return(temp);
}

tramato_pointer succin(tramato_pointer tree)
{
/* trova il successore inorder di tree
   in un albero binario tramato */
   tramato_pointer temp;

   temp = tree->figlio_destro;
   if(!tree->filo_destro)
       while(!temp->filo_sinistro)
	  temp = temp->figlio_sinistro;
   return(temp);
}

void insert_sinistra(tramato_pointer padre, tramato_pointer figlio)
{
/* inserisce figlio come figlio sinistro di padre
   in un albero binario tramato */
   tramato_pointer temp;

   figlio->figlio_sinistro = padre->figlio_sinistro;
   figlio->filo_sinistro = padre->filo_sinistro;
   figlio->figlio_destro = padre;
   figlio->filo_destro = TRUE;
   padre->figlio_sinistro = figlio;
   padre->filo_sinistro = FALSE;
   if(!figlio->filo_sinistro) {    /* trova il nodo precedente a figlio */
      temp = prein(figlio);
      temp->figlio_destro = figlio;

   }
}

void insert_destra(tramato_pointer padre, tramato_pointer figlio)
{
/* inserisce figlio come figlio destro di padre
   in un albero binario tramato */
   tramato_pointer temp;

   figlio->figlio_destro = padre->figlio_destro;
   figlio->filo_destro = padre->filo_destro;
   figlio->figlio_sinistro = padre;
   figlio->filo_sinistro = TRUE;
   padre->figlio_destro = figlio;
   padre->filo_destro = FALSE;
   if(!figlio->filo_destro) {
	temp = succin(figlio);
	temp->figlio_sinistro = figlio;
   }
}

void tinorder(tramato_pointer tree)
{
/* attraversa in modo inorder un albero binario tramato */
   tramato_pointer temp = tree;
   for(;;) {
	temp = succin(temp);
	if(temp == tree) break;
	printf("%5d", temp->dati.chiave);
   }
}

tramato_pointer ricerca(tramato_pointer tree, int chiave)
{
/* fornisce un puntatore al nodo che contiene chiave;
   se tale nodo non esiste, fornisce NULL */
   bool quit = FALSE;

   while(!quit) {
      switch(CONFRONTA(chiave, tree->dati.chiave)) {
	 case -1 : if(!tree->filo_sinistro)
		      tree = tree->figlio_sinistro;
		   else
		      quit = TRUE;
		   break;
	 case  0 : return(tree);
	 case  1 : if(!tree->filo_destro)
		      tree = tree->figlio_destro;
		   else
		      quit = TRUE;
      }
   }
   return(NULL);
}

void insert_nodo(tramato_pointer tree, elemento item)
{
/* se num Š nell'albero puntato da nodo, non fa nulla
   altrimenti aggiungi un nuovo nodo con dati = num */
   tramato_pointer ptr, temp = ricerca_modificata(tree, item.chiave);

   if(temp) {
       /* num non Š nell'albero */
       ptr = (tramato_pointer) malloc(sizeof(albero_tramato));
       if(IS_FULL(ptr)) {
	  fprintf(stderr, "\nMemoria esaurita\n");
	  exit(1);
       }
       ptr->dati = item;
       ptr->figlio_sinistro = ptr->figlio_destro = NULL;
       if(item.chiave < temp->dati.chiave)  insert_sinistra(temp, ptr);
       else  insert_destra(temp, ptr);
   }
}

tramato_pointer ricerca_modificata(tramato_pointer tree, int chiave)
{
/* cerca chiave nell'albero puntato da ptr. Se chiave esiste
   restituisce NULL, se non Š presente restituisce il puntatore
   all'ultimo nodo visitato. */
   bool quit = FALSE;

   if(!tree->filo_sinistro) /* albero non vuoto */
      while(!quit) {
	 switch(CONFRONTA(chiave, tree->dati.chiave)) {
	    case -1 : if(!tree->filo_sinistro)
			 tree = tree->figlio_sinistro;
		      else
			 quit = TRUE;
		      break;
	    case  0 : return(NULL);
	    case  1 : if(!tree->filo_destro)
			 tree = tree->figlio_destro;
		      else
			 quit = TRUE;
	 }
      }
   return(tree);
}

void cancella(tramato_pointer tree, int num)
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

void cancella_nodo01_sinistra(tramato_pointer padre, tramato_pointer figlio)
{
/* cancella figlio di grado 0 o di grado 1 a sinistra di padre
   tramato_pointer trail;

   trail = prein(figlio);
   padre->figlio_sinistro = figlio->figlio_sinistro;
   padre->filo_sinistro = figlio->filo_sinistro;
   if(trail->filo_destro)  trail->figlio_destro = padre;       */
}

void cancella_nodo01_destra(tramato_pointer padre, tramato_pointer figlio)
{
/* cancella figlio di grado 0 o di grado 1 a sinistra di padre
   tramato_pointer next;

   next = succin(figlio);
   padre->figlio_destro = figlio->figlio_destro;
   padre->filo_destro = figlio->filo_destro;
   if(trail->filo_sinistro)  trail->figlio_sinistro = padre;
   free(figlio);                                               */
}

void genera_albero(elemento lista[], int primo, int ultimo,
		   tramato_pointer tree)
{
/* genera una sequenza di inserimenti degli elementi di
   lista[primo] , ... ,lista[ultimo] tale che l'altezza
   dell'albero tree non superi log(ultimo-primo) + 1 */
   int mezzo;

   if(primo <= ultimo) {
      mezzo = (primo + ultimo) / 2;
      insert_nodo(tree, lista[mezzo]);
      genera_albero(lista, primo, mezzo-1, tree);
      genera_albero(lista, mezzo+1, ultimo, tree);
   }
}