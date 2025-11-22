/* 5.4 Operazioni addizionali sugli alberi binari */

#include <stdio.h>

#define FALSE 0
#define TRUE 1

#define IS_FULL(ptr) (!(ptr))
#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))

typedef enum { not, and, or, true, false } logical;
typedef struct nodo *tree_pointer;
typedef struct nodo {
	       tree_pointer figlio_sinistro;
	       logical dati;
	       short int valore;
	       tree_pointer figlio_destro;
	} nodo;

tree_pointer copia(tree_pointer originale);
int equal(tree_pointer primo, tree_pointer secondo);
void valuta(tree_pointer nodo);

int num_nodi_term(tree_pointer ptr);
void swap_tree(tree_pointer ptr);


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
 /* creazione albero d'esempio uguale a quello in figura 5.14 l.a) pag. 202 */
    tree_pointer a,b,c,d,e,x;
    a = (tree_pointer) malloc(sizeof(nodo)); b = (tree_pointer) malloc(sizeof(nodo));
    c = (tree_pointer) malloc(sizeof(nodo)); d = (tree_pointer) malloc(sizeof(nodo));
    e = (tree_pointer) malloc(sizeof(nodo));
    a->dati = 'A';  b->dati = 'B';  c->dati = 'C';  d->dati = 'D';
    e->dati = 'E';
    a->figlio_sinistro = b;
    a->figlio_destro = NULL;
    b->figlio_sinistro = c;
    b->figlio_destro = d;
    c->figlio_sinistro = e;
    c->figlio_destro = NULL;
    d->figlio_sinistro = NULL;
    d->figlio_destro = NULL;
    e->figlio_sinistro = NULL;
    e->figlio_destro = NULL;

    /* prova funzioni */
    x = copia(a);
    if(equal(a, x))  printf("\nGli alberi sono uguali\n");
    else  printf("\nGli alberi non sono uguali\n");
    printf("Il numero di nodi terminali Š %d\n", num_nodi_term(a));
    printf("Attraversamento preorder di a:\n");
    preorder(a);
    printf("\nAttraversamento preorder di a dopo aver scambiato tutti i nodi:\n");
    swap_tree(a);
    preorder(a);
    printf("\n");
}

tree_pointer copia(tree_pointer originale)
{
/* questa funzione restituisce un puntatore ad una copia
   esatta dell'albero originale */
    tree_pointer temp;

    if(originale) {
       temp = (tree_pointer) malloc(sizeof(nodo));
       if(IS_FULL(temp)) {
	  fprintf(stderr, "La memoria Š piena\n");
	  exit(1);
       }
       temp->figlio_sinistro = copia(originale->figlio_sinistro);
       temp->figlio_destro = copia(originale->figlio_destro);
       temp->dati = originale->dati;
       return(temp);
    }
    return(NULL);
}

int equal(tree_pointer primo, tree_pointer secondo)
{
/* questa funzione restituisce FALSE se gli alberi binari
   primo e secondo non sono equivalenti */
   return((!primo && !secondo) ||
	  (primo && secondo && (primo->dati == secondo->dati) &&
	  equal(primo->figlio_sinistro, secondo->figlio_sinistro) &&
	  equal(primo->figlio_destro, secondo->figlio_destro)));
}

void valuta(tree_pointer nodo)
{
/* attraversamento postorder modificato per valutare
   un albero di calcolo di preposizioni */
   if(nodo) {
	valuta(nodo->figlio_sinistro);
	valuta(nodo->figlio_destro);
	switch(nodo->dati) {
	     case not : nodo->valore = !nodo->figlio_destro->valore;
			break;
	     case and : nodo->valore = nodo->figlio_sinistro->valore &&
				       nodo->figlio_destro->valore;
			break;
	     case  or : nodo->valore = nodo->figlio_sinistro->valore ||
				       nodo->figlio_destro->valore;
			break;
	    case true : nodo->valore = TRUE;
			break;
	   case false : nodo->valore = FALSE;
	}
   }
}

/* ESERCIZIO n.1 */
int num_nodi_term(tree_pointer ptr)
{
/* restituisce il numero di nodi terminali */
   if(!ptr) return(0);
   if(!ptr->figlio_sinistro && !ptr->figlio_destro) return(1);
   return(num_nodi_term(ptr->figlio_sinistro) +
	  num_nodi_term(ptr->figlio_destro));
}

/* ESERCIZIO n.2 */
void swap_tree(tree_pointer ptr)
{
/* scambia il figlio sinistro con quello destro di ogni nodo */
   tree_pointer temp;

   if(ptr) {
       swap_tree(ptr->figlio_sinistro);
       swap_tree(ptr->figlio_destro);
       SWAP(ptr->figlio_sinistro, ptr->figlio_destro, temp);
   }
}
