/* ESAME del XX/07/97
   Fusione di due max heap */

#include <stdio.h>

#define MAX_ELEMENTI 100  /* dimensione dell'heap +1 */
#define HEAP_FULL(n)  (n == MAX_ELEMENTI-1)

typedef struct {
		 int chiave;
		 /* altri campi... */
	       }  elemento;

elemento heap1[MAX_ELEMENTI], heap2[MAX_ELEMENTI], fusheap[MAX_ELEMENTI];
int n1 = 0;
int n2 = 0;
int n3 = 0;

void insert_max_heap(elemento heap[], elemento item, int *n);
elemento delete_max_heap(elemento heap[], int *n);

void copia(elemento heap1[], int *n1, elemento heap2[], int n2);
void fondi(elemento heap1[], int n1, elemento heap2[], int n2,
	   elemento fusheap[], int *n3);

void main()
{
  elemento x;
  int i;

  /* prova funzioni */
  x.chiave = 45;
  insert_max_heap(heap1, x, &n1);
  x.chiave = 5;
  insert_max_heap(heap1, x, &n1);
  x.chiave = 10;
  insert_max_heap(heap1, x, &n1);
  x.chiave = 50;
  insert_max_heap(heap1, x, &n1);
  x.chiave = 25;
  insert_max_heap(heap1, x, &n1);

  x.chiave = 145;
  insert_max_heap(heap2, x, &n2);
  x.chiave = 15;
  insert_max_heap(heap2, x, &n2);
  x.chiave = 110;
  insert_max_heap(heap2, x, &n2);
  x.chiave = 55;
  insert_max_heap(heap2, x, &n2);
  x.chiave = 2;
  insert_max_heap(heap2, x, &n2);

  fondi(heap1, n1, heap2, n2, fusheap, &n3);

  printf("\nheap1 : ");
  for(i=1; i<=n1; i++)  printf("%d ", heap1[i].chiave);
  printf("\nheap2 : ");
  for(i=1; i<=n2; i++)  printf("%d ", heap2[i].chiave);
  printf("\nheap fusi : ");
  for(i=1; i<=n3; i++)  printf("%d ", fusheap[i].chiave);
}

void insert_max_heap(elemento heap[], elemento item, int *n)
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

void copia(elemento heap1[], int *m, elemento heap2[], int n)
{
/* copia in heap1 l'heap2 */
   int i;
   for(i=1; i<=n; i++) heap1[i] = heap2[i];
   *m = n;
}

void fondi(elemento heap1[], int m, elemento heap2[], int n,
	   elemento fusheap[], int *nfus)
{
/* Fonde l'heap1 di m elementi e l'heap2 di n elementi in fusheap, *nfus
   Š il numero di elementi di fusheap */
   int i;

   copia(fusheap, nfus, heap1, m);
   for(i=1; i<=n; i++)
       insert_max_heap(fusheap, heap2[i], nfus);
/* Analisi della funzione fondi :
   Vediamo che la funzione copia in fusheap il primo heap, questa operazione
   dipende dal numero degli elementi del primo heap, quindi ha una
   complessit… O(m). Poi inserisce gli n elementi di heap2 in fusheap,
   poichŠ l'inserimento di un elemento in un heap di m elementi ha una
   complessit… O(log m), l'operazione ha una complessit… O(n*log m).
   Quindi la funzione ha una complessit… totale O(m + n*log m). */
}