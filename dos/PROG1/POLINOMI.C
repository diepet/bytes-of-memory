/* 4.4 I polinomi */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define FALSE 0
#define TRUE 1

#define IS_FULL(ptr) (!(ptr))
#define CONFRONTA(x,y) ((x < y) ? -1 : ((x == y) ? 0 : 1))

typedef struct poly_node *poly_pointer;
typedef struct poly_node {
	       int coef;
	       int esp;
	       poly_pointer link;
	} poly_node;

poly_pointer a, b, d;
poly_pointer libero = NULL;

poly_pointer padd(poly_pointer a, poly_pointer b);
void attacca(int coefficiente, int esponente, poly_pointer *ptr);
void erase(poly_pointer *ptr);
poly_pointer get_node(void);
void ret_node(poly_pointer ptr);
void cerase(poly_pointer *ptr);
poly_pointer cpadd(poly_pointer a, poly_pointer b);

void pwrite(poly_pointer ptr);
poly_pointer pread(void);
poly_pointer pmult(poly_pointer a, poly_pointer b);
float pvaluta(poly_pointer ptr, float x);
void cpwrite(poly_pointer ptr);
poly_pointer cpread(void);
poly_pointer cpmult(poly_pointer a, poly_pointer b);
float cpvaluta(poly_pointer ptr, float x);

void main()
{
   poly_pointer a, b, sum, prod;

   /* prova funzioni */
   printf("\nPOLINOMI RAPPRESENTATI CON UNA LISTA CONCATENATA\n");
   printf("Inserisci il primo polinomio in ordine decrescente.\n");
   a = pread();
   pwrite(a);
   printf("\nInserisci il secondo polinomio in ordine decrescente.\n");
   b = pread();
   sum = padd(a, b);
   prod = pmult(a, b);
   printf("Il primo polinomio ‚ : ");
   pwrite(a);
   printf("Il secondo polinomio ‚ : ");
   pwrite(b);
   printf("La somma dei polinomi ‚ : ");
   pwrite(sum);
   printf("Il prodotto dei polinomi ‚ : ");
   pwrite(prod);

   printf("\nPOLINOMI RAPPRESENTATI CON UNA LISTA CONCATENATA CIRCOLARE\n");
   printf("\nInserisci il primo polinomio in ordine decrescente.\n");
   a = cpread();
   printf("\nInserisci il secondo polinomio in ordine decrescente.\n");
   b = cpread();
   sum = cpadd(a, b);
   prod = cpmult(a, b);
   printf("Il primo polinomio ‚ : ");
   cpwrite(a);
   printf("Il secondo polinomio ‚ : ");
   cpwrite(b);
   printf("La somma dei polinomi ‚ : ");
   cpwrite(sum);
   printf("Il prodotto dei polinomi ‚ : ");
   cpwrite(prod);
}

poly_pointer padd(poly_pointer a, poly_pointer b)
{
/* restituisce un polinomio che Š la somma dei polinomi a e b */
   poly_pointer davanti, dietro, temp;
   int sum;

   davanti = (poly_pointer) malloc(sizeof(poly_node));
   if(IS_FULL(davanti)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }
   dietro = davanti;
   while(a && b) {
       switch(CONFRONTA(a->esp, b->esp)) {
	     case -1 : /* a->esp < b->esp */
		       attacca(b->coef, b->esp, &dietro);
		       b = b->link;
		       break;
	     case  0 : /* a->esp == b->esp */
		       sum = a->coef + b->coef;
		       if(sum) attacca(sum, a->esp, &dietro);
		       a = a->link;
		       b = b->link;
		       break;
	     case  1 : /* a->esp > b->esp */
		       attacca(a->coef, a->esp, &dietro);
		       a = a->link;
       }
   }
   /* copia il resto della lista e poi b */
   for(; a; a = a->link)  attacca(a->coef, a->esp, &dietro);
   for(; b; b = b->link)  attacca(b->coef, b->esp, &dietro);
   dietro->link = NULL;
   /* cancella il nodo extra iniziale */
   temp = davanti;  davanti = davanti->link; free(temp);
   return(davanti);
}

void attacca(int coefficiente, int esponente, poly_pointer *ptr)
{
/* crea un nuovo nodo con coef = coefficiente ed
   esp = esponente e lo aggiunge al nodo puntato da ptr;
   ptr viene aggiornato per puntare a questo nuovo nodo */
   poly_pointer temp;

   temp = (poly_pointer) malloc(sizeof(poly_node));
   if(IS_FULL(temp)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }

   temp->coef = coefficiente;
   temp->esp = esponente;
   (*ptr)->link = temp;
   *ptr = temp;
}

void erase(poly_pointer *ptr)
{
/* libera i nodi puntati da ptr */
   poly_pointer temp;

   while(*ptr) {
      temp = *ptr;
      *ptr = (*ptr)->link;
      free(temp);
   }
}

poly_pointer get_node(void)
{
/* fornisce un nodo da utilizzare */
    poly_pointer nodo;

    if(libero) {
	nodo = libero;
	libero = libero->link;
    }
    else {
	nodo = (poly_pointer) malloc(sizeof(poly_node));
	if(IS_FULL(nodo)) {
	    fprintf(stderr, "La memoria Š piena\n");
	    exit(1);
	}
    }
    return(nodo);
}

void ret_node(poly_pointer ptr)
{
/* inserisce un nodo nella lista dei nodi liberi */
   ptr->link = libero;
   libero = ptr;
}

void cerase(poly_pointer *ptr)
{
/* libera la lista circolare ptr */
   poly_pointer temp;

   if(*ptr) {
       temp = (*ptr)->link;
       (*ptr)->link = libero;
       libero = temp;
       (*ptr) = NULL;
   }
}

poly_pointer cpadd(poly_pointer a, poly_pointer b)
{
/* I polinomi a e b sono liste circolari singolarmente
   concatenate con un nodo di testa. Restituisce un polinomio
   che Š somma di a e b */
   poly_pointer d, lastd, starta;
   int sum, done = FALSE;

   starta = a;        /* registra l'inizio di a */
   a = a->link;       /* salta il nodo di testa per a e b */
   b = b->link;
   d = get_node();    /* aquisisce un nodo di testa per a e b */
   d->esp = -1; lastd = d;
   do {
	switch(CONFRONTA(a->esp, b->esp)) {
	    case -1 : /* a->esp < b->esp */
		      attacca(b->coef, b->esp, &lastd);
		      b = b->link;
		      break;
	    case  0 : /* a->esp == b->esp */
		      if(starta == a) done = TRUE;
		      else {
			 sum = a->coef + b->coef;
			 if(sum) attacca(sum, a->esp, &lastd);
			 a = a->link; b = b->link;
		      }
		      break;
	    case  1 : /* a->esp > b->esp */
		      attacca(a->coef, a->esp, &lastd);
		      a = a->link;
	}
  } while(!done);
  lastd->link = d;
  return(d);
}

void pwrite(poly_pointer ptr)
{
   for(; ptr; ptr = ptr->link)
       if(ptr->coef > 0)
	    printf("+%dx^%d ", ptr->coef, ptr->esp);
       else
	    printf("%dx^%d ", ptr->coef, ptr->esp);
   printf("\n");
}


/* ESERCIZIO n.1 */
poly_pointer pread(void)
{
/* restituisce il puntatore a un polinomio inserito dall'utente */
   poly_pointer p, trail, temp;
   int coeff, espo;
   char buffer[10];

   /* crea un nodo iniziale che verr… cancellato alla fine */
   p = trail = (poly_pointer) malloc(sizeof(poly_node));
   if(IS_FULL(p)) {
       fprintf(stderr, "La memoria Š piena\n");
       exit(1);
   }
   while(TRUE) {
       printf("\nInserisci il coefficiente (0 per uscire):"); /* inserimento */
       coeff = atoi(gets(buffer));
       if(coeff == 0) break;   /* uscita dal ciclo */
       printf("Inserisci l'esponente:");
       espo = atoi(gets(buffer));
       attacca(coeff, espo, &trail);
   }

   if(p == trail) {    /* se non Š stato inserito nessuno valore */
	free(p);
	return(NULL);
   }

   trail->link = NULL;
   temp = p;          /* eliminazione del nodo iniziale creato */
   p = p->link;
   ret_node(temp);
   return(p);
}

/* ESERCIZIO n.2 */
poly_pointer pmult(poly_pointer a, poly_pointer b)
{
/* restituisce un polinomio che Š il prodotto dei polinomi a e b */
   poly_pointer d, i, temp, startb = b;

   d = NULL;
   for(; a; a = a->link) {
      /* crea un nodo addizionale per una lista che contiene il prodotto
	 temporaneo */
      temp = i = (poly_pointer) malloc(sizeof(poly_node));
      if(IS_FULL(temp)) {
	    fprintf(stderr, "La memoria Š piena\n");
	    exit(1);
      }
      for(b = startb; b; b = b->link) {
	 /* moltiplica il termine di a con il polinomio b */
	 /* generando il prodotto temporaneo              */
	 attacca(a->coef*b->coef, a->esp+b->esp, &i);
      }
      i->link = NULL;
      /* addiziona il prodotto precedente con il prodotto temporaneo */
      d = padd(d, temp->link);
      erase(&temp);  /* cancella il prodotto temporaneo */
   }
   return(d);
}

/* ESERCIZIO n.3 */
float pvaluta(poly_pointer ptr, float x)
{
/* valuta il valore di un polinomio ptr nel punto x */
   float p = 0;

   for(; ptr; ptr = ptr->link) {
     p += ((float) ptr->coef * pow(x, ptr->esp));
   }

   return(p);
}

void cpwrite(poly_pointer ptr)
{
   for(ptr = ptr->link; ptr->esp != -1; ptr = ptr->link)
       if(ptr->coef > 0)
	    printf("+%dx^%d ", ptr->coef, ptr->esp);
       else
	    printf("%dx^%d ", ptr->coef, ptr->esp);
   printf("\n");
}


/* ESERCIZIO n.4 */
poly_pointer cpread(void)
{
/* restituisce il puntatore a un polinomio rappresentato da una
   lista circolare inserito dall'utente */
   poly_pointer p, trail;
   int coeff, espo;
   char buffer[10];


   p = get_node();      /* crea il nodo di testa */
   p->esp = -1;
   p->link = p;

   trail = p;
   while(TRUE) {
       printf("\nInserisci il coefficiente (0 per uscire):"); /* inserimento */
       coeff = atoi(gets(buffer));
       if(coeff == 0) break;   /* uscita dal ciclo */
       printf("Inserisci l'esponente:");
       espo = atoi(gets(buffer));
       attacca(coeff, espo, &trail);
   }
   trail->link = p; /* attacca l'ultimo nodo con quello di testa */
   return(p);
}

/* ESERCIZIO n.5 */
poly_pointer cpmult(poly_pointer a, poly_pointer b)
{
/* restituisce un polinomio rappresentato da una lista circolare
   che Š il prodotto dei polinomi a e b */
   poly_pointer d, i, temp, startb = b->link;

   d = get_node();   /* crea il nodo di testa */
   d->esp = -1;
   d->link = d;
   for(a = a->link; a->esp != -1; a = a->link) {
      temp = i = get_node(); /* crea il nodo di testa del polinomio */
      i->esp = -1;           /* che contiene il prodotto temporaneo */
      i->link = i;
      for(b = startb; b->esp != -1; b = b->link) {
	 /* moltiplica il termine di a con il polinomio b */
	 /* generando il prodotto temporaneo              */
	 attacca(a->coef*b->coef, a->esp+b->esp, &i);
      }
      i->link = temp;
      /* addiziona il prodotto precedente con il prodotto temporaneo */
      d = cpadd(d, temp);
      cerase(&temp);  /* cancella il prodotto temporaneo */
   }
   return(d);
}

/* ESERCIZIO n.6 */
float cpvaluta(poly_pointer ptr, float x)
{
/* valuta il valore di un polinomio ptr rappresentato da una
   lista circolare nel punto x */
   float p = 0;

   for(ptr = ptr->link; ptr->esp != -1; ptr = ptr->link) {
     p += ((float) ptr->coef * pow(x, ptr->esp));
   }

   return(p);
}