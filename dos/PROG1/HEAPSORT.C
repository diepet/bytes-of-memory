/* 7.7 Ordinamento con heap */

#include <stdio.h>
#include <stdlib.h>

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))

typedef struct {
		 int chiave;
		 /* altri campi... */
	       }  elemento;

void adatta(elemento lista[], int radice, int n);
void heapsort(elemento lista[], int n);

void main()
{
   int i;
   elemento lista[31];

   /* creazione lista casuale */
   randomize();
   printf("\n\n");
   printf("La lista Š : ");
   for(i=1; i<=30; i++) {
      lista[i].chiave = rand() % 500;
      printf("%d ", lista[i].chiave);
   }
   /* prova funzioni */
   heapsort(lista, 30);

   printf("\n\n");
   printf("La lista ordinata con l'heap sort Š : ");
   for(i=1; i<=30; i++)
      printf("%d ", lista[i].chiave);
   printf("\n\n");
}

void adatta(elemento lista[], int radice, int n)
{
/* adatta l'albero binario per ottenere l'heap */
   int figlio, chiaveradice;
   elemento temp;

   temp = lista[radice];
   chiaveradice = lista[radice].chiave ;
   figlio = 2 * radice;   /* figlio a sinistra */
   while(figlio <= n) {
       if((figlio < n) && (lista[figlio].chiave < lista[figlio+1].chiave))
	   figlio++;
       if(chiaveradice > lista[figlio].chiave)
	       /* confronta la radice e figlio max */
	   break;
       lista[figlio/2] = lista[figlio];
	   /* si sposta verso il padre */
       figlio *= 2;
   }
   lista[figlio/2] = temp;
}

void heapsort(elemento lista[], int n)
{
   int i;
   elemento temp;

   for(i = n/2; i > 0; i--)
       adatta(lista, i, n);
   for(i = n-1; i > 0; i--) {
       SWAP(lista[1], lista[i+1], temp);
       adatta(lista, 1, i);
   }
}
