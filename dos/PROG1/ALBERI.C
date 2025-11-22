/* 5.3 Attraversamento degli alberi binari */

#include <stdio.h>

#define MAX_STACK_SIZE 100
#define MAX_CODA_SIZE 101

typedef struct nodo *tree_pointer;
typedef struct nodo {
	       int dati;
	       tree_pointer figlio_sinistro, figlio_destro;
	} nodo;


tree_pointer stack[MAX_STACK_SIZE];
tree_pointer coda[MAX_CODA_SIZE];

void inorder(tree_pointer ptr);
void preorder(tree_pointer ptr);
void postorder(tree_pointer ptr);
void iter_inorder(tree_pointer nodo);
void level_order(tree_pointer ptr);

void iter_preorder(tree_pointer nodo);
void iter_postorder(tree_pointer nodo);
void add(int *top, tree_pointer ptr);
tree_pointer delet(int *top);
void addc(int davanti, int *dietro, tree_pointer ptr);
tree_pointer deletec(int *davanti, int dietro);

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
    printf("\n\nL'attraversamento inorder Š   : ");
    iter_inorder(a);
    printf("\nL'attraversamento preorder Š  : ");
    iter_preorder(a);
    printf("\nL'attraversamento postorder Š : ");
    postorder(a);
    printf("\nL'attraversamento in ordine di livello Š : ");
    level_order(a);
    printf("\n");
}

void inorder(tree_pointer ptr)
{
/* attraversamento inorder dell'albero */
   if(ptr) {
       inorder(ptr->figlio_sinistro);
       printf("%c ", ptr->dati);
       inorder(ptr->figlio_destro);
   }
}

void preorder(tree_pointer ptr)
{
/* attraversamento preorder dell'albero */
   if(ptr) {
       printf("%c ", ptr->dati);
       preorder(ptr->figlio_sinistro);
       preorder(ptr->figlio_destro);
   }
}

void postorder(tree_pointer ptr)
{
/* attraversamento postorder dell'albero */
   if(ptr) {
       postorder(ptr->figlio_sinistro);
       postorder(ptr->figlio_destro);
       printf("%c ", ptr->dati);
   }
}

void iter_inorder(tree_pointer nodo)
{
/* attraversamento inorder iterativo dell'albero */
   int top = -1;

   for(;;) {
       for(; nodo; nodo = nodo->figlio_sinistro)
	   add(&top, nodo);  /* inserisce nello stack */
       nodo = delet(&top);   /* elimina dallo stack */
       if(!nodo) break;      /* stack vuoto */
       printf("%c ", nodo->dati);
       nodo = nodo->figlio_destro;
   }
}

void level_order(tree_pointer ptr)
{
/* attraversamento in ordine di livello */
   int davanti = 0, dietro = 0;

   if(!ptr) return;  /* albero vuoto */
   addc(davanti, &dietro, ptr);
   for(;;) {
       ptr = deletec(&davanti, dietro);
       if(ptr) {
	  printf("%c ", ptr->dati);
	  if(ptr->figlio_sinistro)
	     addc(davanti, &dietro, ptr->figlio_sinistro);
	  if(ptr->figlio_destro)
	     addc(davanti, &dietro, ptr->figlio_destro);
       }
       else break;
   }
}

/* ESERCIZIO n.5 */
void iter_preorder(tree_pointer nodo)
{
/* attraversamento preorder iterativo dell'albero */
   int top = -1;

   for(;;) {
       for(; nodo; nodo = nodo->figlio_sinistro) {
	   printf("%c ", nodo->dati);
	   add(&top, nodo);  /* inserisce nello stack */
       }
       nodo = delet(&top);   /* elimina dallo stack */
       if(!nodo) break;      /* stack vuoto */
       nodo = nodo->figlio_destro;
   }
}

/* ESERCIZIO n.6 */
void iter_postorder(tree_pointer nodo)
{
/* attraversamento postorder iterativo dell'albero */
/*
   int top = -1;

   for(;;) {
       while(nodo) {
	 for(; nodo; nodo = nodo->figlio_sinistro)
	     add(&top, nodo);
	 nodo = delet(&top);
	 add(&top, nodo);
	 nodo = nodo->figlio_destro;
       }
       nodo = delet(&top);
       if(!nodo) break;
       printf("%c ", nodo->dati);
   }
*/
}

/* ESERCIZIO n.7 */
void add(int *top, tree_pointer ptr)
{
/* aggiunge un elemento nello stack */
   if(*top > MAX_STACK_SIZE-1) {
	 printf("\nStack pieno !\n");
	 return;
   }
   stack[++(*top)] = ptr;
}
tree_pointer delet(int *top)
{
/* elimina un elemento dallo stack, se lo stack Š vuoto restituisce NULL */
   if(*top == -1) return(NULL);
   return(stack[(*top)--]);
}

/* ESERCIZIO n.8 */
void addc(int davanti, int *dietro, tree_pointer ptr)
{
/* aggiunge un elemento alla coda circolare */
    *dietro = (*dietro + 1) % MAX_CODA_SIZE;
    if(davanti == *dietro) {
	*dietro = (*dietro - 1) % MAX_CODA_SIZE;
	printf("\nCoda piena !\n");
	return;
    }
    coda[*dietro] = ptr;
}
tree_pointer deletec(int *davanti, int dietro)
{
/* elimina un elemento dalla coda circolare, se la coda Š vuota
   restituisce NULL */
    if(*davanti == dietro)  return(NULL);
    *davanti = (*davanti + 1) % MAX_CODA_SIZE;
    return(coda[*davanti]);
}