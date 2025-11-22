/* 4.5 Operazioni addizionali sulle liste */

#include <stdio.h>

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))
#define IS_FULL(ptr) (!(ptr))
#define IS_EMPTY(ptr) (!(ptr))

typedef struct list_node *list_pointer;
typedef struct list_node {
	       int dati;
	       list_pointer link;
	} list_node;

list_pointer ptr = NULL;

list_pointer inverti(list_pointer lead);
list_pointer concatena(list_pointer ptr1, list_pointer ptr2);
void inser_davanti(list_pointer *ptr, list_pointer nodo);
int dim(list_pointer ptr);

void cprint_list(list_pointer ptr);
list_pointer cerca(list_pointer ptr, int num);
void cancella(list_pointer *ptr, int num);
list_pointer cconcatena(list_pointer ptr1, list_pointer ptr2);
list_pointer cinverti(list_pointer lead);

void main()
{
   /* creazione di due liste concatenate circolari */
   list_pointer a,b,c,d,e;
   list_pointer a1,b1,c1,d1,e1;
   a = (list_pointer) malloc(sizeof(list_node));
   b = (list_pointer) malloc(sizeof(list_node));
   c = (list_pointer) malloc(sizeof(list_node));
   d = (list_pointer) malloc(sizeof(list_node));
   e = (list_pointer) malloc(sizeof(list_node));
   a1= (list_pointer) malloc(sizeof(list_node));
   b1= (list_pointer) malloc(sizeof(list_node));
   c1= (list_pointer) malloc(sizeof(list_node));
   d1= (list_pointer) malloc(sizeof(list_node));
   e1= (list_pointer) malloc(sizeof(list_node));
   a->link = b;
   b->link = c;
   c->link = d;
   d->link = a;
   a->dati = 10;
   b->dati = 20;
   c->dati = 30;
   d->dati = 40;
   e->dati = 50;
   a1->link = b1;
   b1->link = c1;
   c1->link = d1;
   d1->link = a1;
   a1->dati = 60;
   b1->dati = 70;
   c1->dati = 80;
   d1->dati = 90;
   e1->dati = 99;

   /* prova funzioni */
   cprint_list(a);
   cprint_list(a1);
   cprint_list(cinverti(a));
}

list_pointer inverti(list_pointer lead)
{
/* inverte la lista puntata da lead */
    list_pointer middle, trail;

    middle = NULL;
    while(lead) {
	trail = middle;
	middle = lead;
	lead = lead->link;
	middle->link = trail;
    }
    return(middle);
}


list_pointer concatena(list_pointer ptr1, list_pointer ptr2)
{
/* produce una nuova lista che contiene la lista ptr1
   seguita dalla lista ptr2. La lista puntata da ptr1
   viene modificata in modo permanente */
   list_pointer temp;

   if(IS_EMPTY(ptr1)) {
	 return(ptr2);
   }
   else {
      if (!IS_EMPTY(ptr2)) {
	 for(temp = ptr1; temp->link; temp = temp->link);
	 temp->link = ptr2;
      }
   }
   return(ptr1);
}

void inser_davanti(list_pointer *ptr, list_pointer nodo)
{
/* inserisce un nodo in testa alla lista circolare ptr,
   dove ptr Š l'ultimo nodo della lista */
   if(!(*ptr)) {
/* lista vuota; cambia ptr per puntare al nuovo nodo */
      *ptr = nodo;
      nodo->link = nodo;
   }
   else {
/* lista non vuota; aggiunge un nuovo nodo davanti */
      nodo->link = (*ptr)->link;
      (*ptr)->link = nodo;
   }
}

int dim(list_pointer ptr)
{
/* trova la dimensione della lista circolare ptr */
   list_pointer temp;
   int conta = 0;
   if(ptr) {
       temp = ptr;
       do {
	    conta++;
	    temp = temp->link;
       } while(temp != ptr);
   }
   return(conta);
}

void cprint_list(list_pointer ptr)
{
   list_pointer temp;

   printf("la lista Š: ");
   if(ptr) {
       temp = ptr;
       do {
	    printf("%d ", temp->dati);
	    temp = temp->link;
       } while(temp != ptr);
   }
   printf("\n");
}


/* ESERCIZIO n.1 */
list_pointer cerca(list_pointer ptr, int num)
{
/* cerca un numero in una lista circolare e restituisce il puntatore
   al nodo che contiene il numero, se il numero non Š presente
   restituisce NULL */
   list_pointer temp;
   if(ptr) {
       temp = ptr;
       do {
	    temp = temp->link;
	    if(temp->dati == num) return(temp);
       } while(temp != ptr);
   }
   return(NULL);
}

/* ESERCIZIO n.2 */
void cancella(list_pointer *ptr, int num)
{
/* cancella il nodo che contiene num nella lista circolare *ptr */
   list_pointer nodo, trail;

   /* se il nodo con num esiste */
   if(nodo = cerca(*ptr, num)) {
       /* se la lista Š composta da un unico nodo */
       if(nodo == nodo->link) {
	   *ptr = NULL;
       }
       else {
	   /* cerca il nodo precedente a quello da cancellare */
	   for(trail = *ptr; trail->link != nodo; trail = trail->link);
	   trail->link = nodo->link;
	   /* se il nodo cancellato Š il primo modifica *ptr */
	   if(nodo == *ptr) *ptr = (*ptr)->link;
       }
       free(nodo);
   }
}

/* ESERCIZIO n.3 */
list_pointer cconcatena(list_pointer ptr1, list_pointer ptr2)
{
/* concatena due liste circolari puntate all'ultimo nodo */
    list_pointer temp;
    SWAP(ptr1->link, ptr2->link, temp);
    return(ptr2);
/* Analisi funzione cconcatena :
   La funzione ha una complessit… O(1) poichŠ per concatenare due liste
   circolari puntate all'ultimo nodo basta scambiare i due puntatori,
   operazione il cui tempo Š costante. */
}

/* ESERCIZIO n.4 */
list_pointer cinverti(list_pointer lead)
{
/* inverte la lista circolare puntata da lead */

}