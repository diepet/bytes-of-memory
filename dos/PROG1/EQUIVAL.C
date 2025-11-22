/* 4.6 Le relazioni di equivalenza */

#include <stdio.h>

#define MAX_SIZE 24
#define FALSE 0
#define TRUE 1

#define IS_FULL(ptr) (!(ptr))

typedef struct nodo *node_pointer;
typedef struct nodo {
	       int dati;
	       node_pointer link;
	} nodo;

void main(void)
{
    short int out[MAX_SIZE];
    node_pointer seq[MAX_SIZE];
    node_pointer x, y, top;
    int i, j, n;

    printf("Digita la dimensione (<= %d) : ", MAX_SIZE);
    scanf("%d", &n);
    for(i=0; i<n; i++) {
    /* inizializza seq e out */
       out[i] = TRUE;  seq[i] = NULL;
    }

    /* FASE 1 : Input delle coppie di equivalenza */
    printf("Digita una coppia di numeri (-1 -1 per uscire) : ");
    scanf("%d%d", &i, &j);
    while(i >= 0) {
	x = (node_pointer) malloc(sizeof(nodo));
	if(IS_FULL(x)) {
	     fprintf(stderr, "La memoria Š piena\n");
	     exit(1);
	}
	x->dati = j;  x->link = seq[i];  seq[i] = x;
	x = (node_pointer) malloc(sizeof(nodo));
	if(IS_FULL(x)) {
	     fprintf(stderr, "La memoria Š piena\n");
	     exit(1);
	}
	x->dati = i;  x->link = seq[j];  seq[j] = x;
	printf("Digita una coppia di numeri (-1 -1 per uscire) : ");
	scanf("%d%d", &i, &j);
    }
    /* FASE 2 : Output delle classi di equivalenza */
    for(i=0; i<n; i++) {
	if(out[i]) {
	    printf("\nNuova classe : %5d", i);
	    out[i] = FALSE;   /* imposta la classe a FALSE */
	    x = seq[i]; top = NULL; /* inizializza lo stack */
	    for(;;) {         /* trova il resto della classe */
		 while(x) {   /* elabora la lista */
		     j = x->dati;
		     if(out[j]) {
			 printf("%5d", j);  out[j] = FALSE;
			 y = x->link;  x->link = top;  top = x;  x = y;
		     }
		     else
			x = x->link;
		 }
		 if(!top) break;
		 x = seq[top->dati];  top = top->link;
	    }
	}
    }
}