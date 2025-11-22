/* 5.6 Heap */

#include <stdio.h>

#define MAX_ELEMENTI 200  /* dimensione dell'heap +1 */
#define HEAP_FULL(n)  (n == MAX_ELEMENTI-1)
#define HEAP_EMPTY(n)  (!n)

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))

typedef struct {
		 int chiave;
		 /* altri campi... */
	       }  elemento;

elemento heap[MAX_ELEMENTI];
int n = 0;

void insert_max_heap(elemento item, int *n);
elemento delete_max_heap(int *n);

void modifica(int pos, int priorita, int *n);
void cancella(int pos, int *n);

void main()
{
  elemento x;
  int i;

   /* prova funzioni */
  x.chiave = 45;
  insert_max_heap(x, &n);
  x.chiave = 5;
  insert_max_heap(x, &n);
  x.chiave = 10;
  insert_max_heap(x, &n);
  x.chiave = 50;
  insert_max_heap(x, &n);
  x.chiave = 25;
  insert_max_heap(x, &n);
  x.chiave = 35;
  insert_max_heap(x, &n);
  x.chiave = 65;
  insert_max_heap(x, &n);
  printf("\nL'heap Š : ");
  for(i=1; i<=n; i++)  printf("%d ", heap[i].chiave);

  x = delete_max_heap(&n);
  printf("\nL'heap dopo aver estratto un elemento Š : ");
  for(i=1; i<=n; i++)  printf("%d ", heap[i].chiave);

  cancella(2, &n);
  printf("\nL'heap dopo aver cancellato il secondo elemento : ");
  for(i=1; i<=n; i++)  printf("%d ", heap[i].chiave);

  modifica(3, 70, &n);
  printf("\nL'heap dopo aver modificato il terzo elemento in 70 : ");
  for(i=1; i<=n; i++)  printf("%d ", heap[i].chiave);
  printf("\n");
}

void insert_max_heap(elemento item, int *n)
{
/* inserisce item in un heap massimo
   di dimensione corrente *n */
   int i;

   if(HEAP_FULL(*n)) {
	fprintf(stderr, "L'heap Š pieno.\n");
	exit(1);
   }
   i = ++(*n);
   while((i != 1) && (item.chiave > heap[i/2].chiave)) {
       heap[i] = heap[i/2];
       i /= 2;
   }
   heap[i] = item;
}

elemento delete_max_heap(int *n)
{
/* cancella l'elemento con il valore della chiave maggiore */
   int padre, figlio;
   elemento item, temp;

   if(HEAP_EMPTY(*n)) {
	fprintf(stderr, "L'heap Š vuoto.\n");
	exit(1);
   }

   /* salva il valore dell'elemento con la chiave maggiore */
   item = heap[1];
   /* usa l'ultimo elemento dell'heap per modificare l'heap */
   temp = heap[(*n)--];
   padre = 1;
   figlio = 2;
   while(figlio <= *n) {
	/* trova il figlio pi— grande del padre corrente */
	if((figlio < n) && (heap[figlio].chiave < heap[figlio+1].chiave))
	     figlio++;
	if(temp.chiave >= heap[figlio].chiave) break;
	/* passa al livello inferiore */
	heap[padre] = heap[figlio];
	padre = figlio;
	figlio *= 2;
   }
   heap[padre] = temp;
   return(item);
}

/* ESERCIZIO n.3 */
void modifica(int pos, int priorita, int *n)
{
/* modifica la priorit… dell'elemento in posizione pos in un max heap */
   elemento temp;
   int i = pos;

   if(pos > *n || HEAP_EMPTY(*n)) {
	fprintf(stderr, "L'elemento non esiste.\n");
	exit(1);
   }

   heap[pos].chiave = priorita;

   while((i != 1) && (heap[i].chiave > heap[i/2].chiave)) {
       SWAP(heap[i], heap[i/2], temp);
       i /= 2;
   }
   if(heap[pos].chiave < heap[pos*2].chiave)
	 SWAP(heap[pos], heap[pos*2], temp);
   if(heap[i].chiave < heap[(pos*2)+1].chiave)
	 SWAP(heap[pos], heap[(pos*2)+1], temp);

/* la funzione ha una complessit… O(log n) poichŠ nel caso peggiore (se
   modifichiamo la priorita dell'ultimo elemento maggiore del primo) il
   ciclo while viene eseguito log n + 1 volte. */
}

/* ESERCIZIO n.4 */
void cancella(int pos, int *n)
{
/* cancella l'elemento in posizione pos in un max heap */
   elemento temp;
   int i = pos;

   if(pos > *n || HEAP_EMPTY(*n)) {
	fprintf(stderr, "L'elemento non esiste.\n");
	exit(1);
   }

   modifica(pos, heap[1].chiave + 1, n);
   delete_max_heap(n);
}