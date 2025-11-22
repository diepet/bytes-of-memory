/* 4.2 Liste singolarmente concatenate */

#include <stdio.h>

#define IS_FULL(ptr) (!(ptr))

typedef struct list_node *list_pointer;
typedef struct list_node {
	       int dati;
	       list_pointer link;
	} list_node;

list_pointer ptr = NULL;

list_pointer crea2();
void inserisci(list_pointer *ptr, list_pointer nodo);
void delet(list_pointer *ptr, list_pointer trail, list_pointer nodo);
void print_list(list_pointer ptr);

void delete2(list_pointer *ptr, list_pointer trail);
list_pointer cerca(list_pointer ptr, int num);
void deletenum(list_pointer *ptr, int num);
int nodi(list_pointer ptr);
void deletedisp(list_pointer *ptr);
list_pointer fondiord(list_pointer ptr1, list_pointer ptr2);
void fondi(list_pointer ptr1, list_pointer ptr2);

void main()
{
   list_pointer ptr1;

   ptr = crea2();
   ptr->link->link = crea2();
   inserisci(&ptr, ptr->link);
   ptr1 = crea2();
   ptr1->link->link = crea2();
   inserisci(&ptr1, ptr1->link);
   inserisci(&ptr1, ptr1->link);
   inserisci(&ptr1, ptr1->link);
   inserisci(&ptr1, ptr1->link);

   print_list (ptr);
   print_list (ptr1);
   fondi(ptr, ptr1);
   print_list (ptr);
}

list_pointer crea2()
{
/* crea una lista concatenata con due nodi */

   list_pointer primo, secondo;

   primo = (list_pointer) malloc(sizeof(list_node));
   secondo = (list_pointer) malloc(sizeof(list_node));
   secondo->link = NULL;
   secondo->dati = 20;
   primo->dati = 10;
   primo->link = secondo;
   return primo;
}

void inserisci(list_pointer *ptr, list_pointer nodo)
{
/* inserisce un nuovo nodo con il campo dati = 50
   nella lista ptr dopo nodo */

   list_pointer temp;

   temp = (list_pointer) malloc(sizeof(list_node));
   if(IS_FULL(temp)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }
   temp->dati = 50;
   if(*ptr) {
       temp->link = nodo->link;
       nodo->link = temp;
   }
   else {
       temp->link = NULL;
       *ptr = temp;
   }
}

void delet(list_pointer *ptr, list_pointer trail, list_pointer nodo)
{
/* cancella un nodo dalla lista; trail Š il nodo precedente;
   ptr Š l'inizio della lista */

   if(trail) {
       trail->link = nodo->link;
   }
   else {
       *ptr = (*ptr)->link;
   }
   free(nodo);
}

void print_list(list_pointer ptr)
{
   printf("La lista contiene: ");
   for(; ptr; ptr = ptr->link)
       printf("%4d", ptr->dati);
   printf("\n");
}

/* ESERCIZIO n.1 */
void delete2(list_pointer *ptr, list_pointer trail)
{
/* cancella il nodo dopo trail, ptr Š l'inizio della lista */

   list_pointer temp; /* contiene il puntatore del nodo che verr… cancellato */

   if(trail) {
       temp = trail->link;
       trail->link = trail->link->link;
   }
   else {
       temp = *ptr;
       *ptr = (*ptr)->link;
   }
   free(temp);
}

/* ESERCIZIO n.2 */
list_pointer cerca(list_pointer ptr, int num)
{
/* cerca un numero in una lista, se il numero si trova nella lista
   la funzione restituisce il puntatore al nodo altrimenti
   restituisce NULL */

   while((ptr) && (ptr->dati != num))  ptr = ptr->link;
   return(ptr);
}

/* ESERCIZIO n.3 */
void deletenum(list_pointer *ptr, int num)
{
/* cancella num dalla lista se Š presente */

   list_pointer temp, trail = *ptr;

   if(temp = cerca(*ptr, num)) {
       if(*ptr == temp) {
	   /* se il numero si trova nel primo nodo (cioŠ *ptr == temp) lo
	      cancella subito */
	   *ptr = (*ptr)->link;
       }
       else {
	  /* altrimenti cerca con questo ciclo while il nodo precedente
	     a quello da cancellare */
	   while(trail->link != temp)  trail = trail->link;
	   trail->link = temp->link;
       }
       free(temp);
   }
}

/* ESERCIZIO n.4 */
int nodi(list_pointer ptr)
{
/* restituisce il numero dei nodi della lista ptr */

   int n = 0;
   for(; ptr; ptr = ptr->link)
       n++;
   return(n);
}

/* ESERCIZIO n.5 */
void deletedisp(list_pointer *ptr)
{
/* cancella in una lista i nodi di posizione dispari */

   list_pointer temp = *ptr, temp2;

   if(*ptr) {
       *ptr = (*ptr)->link;   /* cancellano il primo nodo */
       free(temp);

       temp = *ptr;           /* cancellano gli altri */
       while(temp && temp->link) {
	    temp2 = temp->link;
	    temp->link = temp->link->link;
	    free(temp2);
	    temp = temp->link;
       }
   }
}

/* ESERCIZIO n.6 */
list_pointer fondiord(list_pointer ptr1, list_pointer ptr2)
{
/* fonde due liste concatenate ordinate */
   list_pointer ptr, i, j, next;

   if(ptr1->dati < ptr2->dati) {
      ptr = i = ptr1;
      j = ptr2;
   }
   else {
      ptr = i = ptr2;
      j = ptr1;
   }

   while(i && j) {
      if(i->dati < j->dati) {
	   i = i->link;
	   ptr1->link = j;
	   ptr1 = i;
      }
      else {
	   j = j->link;
	   ptr2->link = i;
	   ptr2 = j;
      }
   }
}

/* ESERCIZIO n.7 */
void fondi(list_pointer ptr1, list_pointer ptr2)
{
/* fonde due liste (x1,x2,...,xn) e (y1,y2,...,ym) in un unica lista
   (x1,y1,x2,y2,..,xm,ym,xm+1,...,xn) se m <= n oppure (x1,y1,x2,y2,..,xn,yn,
   yn+1,...,ym) se m > n. */
   list_pointer a = ptr1, b = ptr2;

   while(a && b) {
      ptr1 = a->link;
      ptr2 = b->link;
      a->link = b;
      b->link = ptr1;
      a = ptr1;
      b = ptr2;
   }
}

/* ESERCIZIO n.8 */
