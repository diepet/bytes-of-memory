/* ESAME del XX/02/97
   Scrivere una funzione che cancella in un albero binario tutti i nodi che
   hanno un solo figlio. Se un nodo viene cancellato, esso deve essere
   rimpiazzato dal suo unico figlio. */

#include <stdio.h>

#define IS_FULL(ptr) (!(ptr))
#define IS_EMPTY(ptr) (!(ptr))

typedef struct nodo *tree_pointer;
typedef struct nodo {
	       char dati;
	       tree_pointer figlio_sinistro, figlio_destro;
	} nodo;

void canc_figlio(tree_pointer *ptr);

void preorder(tree_pointer ptr)
{
/* attraversamento preorder dell'albero */
   if(ptr) {
       printf("%c ", ptr->dati);
       preorder(ptr->figlio_sinistro);
       preorder(ptr->figlio_destro);
   }
}
void main(void)
{
/* creazione albero d'esempio uguale a quello in figura 5.14 l.b) pag. 202 */
    tree_pointer a,b,c,d,e,f,g,h,i;
    a = (tree_pointer) malloc(sizeof(nodo)); b = (tree_pointer) malloc(sizeof(nodo));
    c = (tree_pointer) malloc(sizeof(nodo)); d = (tree_pointer) malloc(sizeof(nodo));
    e = (tree_pointer) malloc(sizeof(nodo)); f = (tree_pointer) malloc(sizeof(nodo));
    g = (tree_pointer) malloc(sizeof(nodo)); h = (tree_pointer) malloc(sizeof(nodo));
    i = (tree_pointer) malloc(sizeof(nodo));
    a->dati = 'A';  b->dati = 'B';  c->dati = 'C';  d->dati = 'D';
    e->dati = 'E';  f->dati = 'F';  g->dati = 'G';  h->dati = 'H';
    i->dati = 'I';
    a->figlio_sinistro = b;
    a->figlio_destro = NULL;
    b->figlio_sinistro = c;
    b->figlio_destro = d;
    c->figlio_sinistro = e;
    c->figlio_destro = f;
    d->figlio_sinistro = NULL;
    d->figlio_destro = g;
    e->figlio_sinistro = NULL;
    e->figlio_destro = NULL;
    f->figlio_sinistro = NULL;
    f->figlio_destro = h;
    g->figlio_sinistro = NULL;
    g->figlio_destro = NULL;
    h->figlio_sinistro = i;
    h->figlio_destro = NULL;
    i->figlio_sinistro = NULL;
    i->figlio_destro = NULL;

    /* prova funzioni */
    printf("\nL'albero in preorder Š : ");
    preorder(a);
    printf("\nL'albero eliminato dei nodi di grado uno in preorder Š : ");
//    canc_figlio(&a);
    preorder(a);
    printf("\n");
}

void canc_figlio(tree_pointer *ptr)
{
   if(IS_EMPTY(*ptr)) return;
   if((*ptr)->figlio_sinistro && (*ptr)->figlio_destro) {
     canc_figlio(&(*ptr)->figlio_sinistro);
     canc_figlio(&(*ptr)->figlio_destro);
   }
   if((*ptr)->figlio_sinistro)
      (*ptr)->figlio_sinistro = *ptr;
   if((*ptr)->figlio_destro)
      (*ptr)->figlio_destro = *ptr;
}