/* ESAME del XX/06/97
   Scrivere una funzione che dato un albero binari di interi (di profondita h)
   nŠ effetua il completamento fino a tale profondit…, assegnando ad ognuno
   dei nuovi aggiunti l'etichetta del pi— vicino antenato appartenente
   all'albero originario */

#include <stdio.h>

#define IS_FULL(ptr) (!(ptr))
#define IS_EMPTY(ptr) (!(ptr))

typedef struct nodo *tree_pointer;
typedef struct nodo {
	       int dati;
	       tree_pointer figlio_sinistro, figlio_destro;
	} nodo;

int altezza(tree_pointer ptr);
tree_pointer crea_albero_completo(int h, int num);
void riempi_albero_altezza(tree_pointer ptr, int h);
void riempi_albero(tree_pointer ptr);

void preorder(tree_pointer ptr)
{
/* attraversamento preorder dell'albero */
   if(ptr) {
       printf("%c ", ptr->dati);
       preorder(ptr->figlio_sinistro);
       preorder(ptr->figlio_destro);
   }
}


void main()
{
 /* creazione albero d'esempio uguale a quello in figura 5.14 l.b) pag. 202 */
    tree_pointer a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q;
    a = (tree_pointer) malloc(sizeof(nodo)); b = (tree_pointer) malloc(sizeof(nodo));
    c = (tree_pointer) malloc(sizeof(nodo)); d = (tree_pointer) malloc(sizeof(nodo));
    e = (tree_pointer) malloc(sizeof(nodo)); f = (tree_pointer) malloc(sizeof(nodo));
    g = (tree_pointer) malloc(sizeof(nodo)); h = (tree_pointer) malloc(sizeof(nodo));
    i = (tree_pointer) malloc(sizeof(nodo)); j = (tree_pointer) malloc(sizeof(nodo));
    k = (tree_pointer) malloc(sizeof(nodo)); l = (tree_pointer) malloc(sizeof(nodo));
    m = (tree_pointer) malloc(sizeof(nodo)); n = (tree_pointer) malloc(sizeof(nodo));
    n = (tree_pointer) malloc(sizeof(nodo)); o = (tree_pointer) malloc(sizeof(nodo));
    n = (tree_pointer) malloc(sizeof(nodo)); q = (tree_pointer) malloc(sizeof(nodo));
    a->dati = 'A';  b->dati = 'B';  c->dati = 'C';  d->dati = 'D';
    e->dati = 'E';  f->dati = 'F';  g->dati = 'G';  h->dati = 'H';
    i->dati = 'I';  j->dati = 'J';  k->dati = 'K';  l->dati = 'L';
    m->dati = 'M';  n->dati = 'N';  o->dati = 'O';  p->dati = 'P';
    q->dati = 'Q';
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
    printf("\nL'altezza dell'albero Š %d\n", altezza(a));
    riempi_albero(a);
    printf("\nL'albero riempito in preorder Š : ");
    preorder(a);
    printf("\n");
}

int altezza(tree_pointer ptr)
{
/* restituisce l'altezza di ptr */
   int sh, dh;

   if(IS_EMPTY(ptr)) return(0);
   sh = altezza(ptr->figlio_sinistro);
   dh = altezza(ptr->figlio_destro);
   if(sh > dh)
      return(1 + sh);
   else
      return(1 + dh);
}

tree_pointer crea_albero_completo(int h, int num)
{
/* crea un albero binario completo i cui nodi contengono num di altezza h,
   e restituisce il puntatore all'albero */
   tree_pointer ptr;

   if(h == 0) return(NULL);

   ptr = (tree_pointer) malloc(sizeof(nodo));
   if(IS_FULL(ptr)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }
   ptr->dati = num;
   ptr->figlio_sinistro = crea_albero_completo(h - 1, num);
   ptr->figlio_destro = crea_albero_completo(h - 1, num);
   return(ptr);
}

void riempi_albero_altezza(tree_pointer ptr, int h)
{
/* riempe un albero binario di altezza h */
   if(h == 0) return;

   if(!ptr->figlio_sinistro)
       ptr->figlio_sinistro = crea_albero_completo(h - 1, ptr->dati);
   else
       riempi_albero_altezza(ptr->figlio_sinistro, h - 1);

   if(!ptr->figlio_destro)
       ptr->figlio_destro = crea_albero_completo(h - 1, ptr->dati);
   else
       riempi_albero_altezza(ptr->figlio_destro, h - 1);
}

/*******************************************/
void riempi_albero(tree_pointer ptr)
{
/* riempe un albero binario */
   riempi_albero_altezza(ptr, altezza(ptr));
}
/*******************************************/