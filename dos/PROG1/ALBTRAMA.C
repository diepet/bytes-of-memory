/* 5.5 Alberi binari tramati */

#include <stdio.h>

#define FALSE 0
#define TRUE 1

typedef struct albero_tramato *tramato_pointer;
typedef struct albero_tramato {
	       short int filo_sinistro;
	       tramato_pointer figlio_sinistro;
	       char dati;
	       tramato_pointer figlio_destro;
	       short int filo_destro;
	} albero_tramato;

tramato_pointer succin(tramato_pointer tree);
void tinorder(tramato_pointer tree);
void insert_destra(tramato_pointer padre, tramato_pointer figlio);

void insert_sinistra(tramato_pointer padre, tramato_pointer figlio);
tramato_pointer prein(tramato_pointer tree);

void main()
{
    tramato_pointer testa,a,b,c,d,e,f,g,h;
    a = (tramato_pointer) malloc(sizeof(albero_tramato)); b = (tramato_pointer) malloc(sizeof(albero_tramato));
    c = (tramato_pointer) malloc(sizeof(albero_tramato)); d = (tramato_pointer) malloc(sizeof(albero_tramato));
    e = (tramato_pointer) malloc(sizeof(albero_tramato)); f = (tramato_pointer) malloc(sizeof(albero_tramato));
    g = (tramato_pointer) malloc(sizeof(albero_tramato)); h = (tramato_pointer) malloc(sizeof(albero_tramato));
    testa = (tramato_pointer) malloc(sizeof(albero_tramato));
    testa->figlio_sinistro = testa;
    testa->filo_sinistro = TRUE;
    testa->figlio_destro = testa;
    testa->filo_destro = FALSE;
    a->dati = 'A';  b->dati = 'B';  c->dati = 'C';  d->dati = 'D';
    e->dati = 'E';  f->dati = 'F';  g->dati = 'G';  h->dati = 'H';
    insert_sinistra(testa, a);
    insert_destra(a, b);
    insert_sinistra(b, c);
    insert_sinistra(c, d);
    insert_destra(c, e);
    insert_sinistra(b, g);
    printf("\n\n");
    tinorder(testa);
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

void tinorder(tramato_pointer tree)
{
/* attraversa in modo inorder un albero binario tramato */
    tramato_pointer temp = tree;
    for(;;) {
	temp = succin(temp);
	if(temp == tree) break;
	printf("%3c", temp->dati);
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

/* ESERCIZIO n.3 */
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