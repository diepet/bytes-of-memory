/* 7.4 Ordinamento rapido (quick sort) */

#include <stdio.h>
#include <stdlib.h>

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))

typedef struct {
		 int chiave;
		 /* altri campi... */
	       } elemento;

void quicksort(elemento lista[], int primo, int ultimo);

void main()
{
   int i;
   elemento lista[30];

   /* creazione lista casuale */
   randomize();
   printf("\n\n");
   printf("La lista Š : ");
   for(i=0; i<30; i++) {
      lista[i].chiave = rand() % 500;
      printf("%d ", lista[i].chiave);
   }
   /* prova funzioni */
   quicksort(lista, 0, 29);

   printf("\n\n");
   printf("La lista ordinata con il quick sort Š : ");
   for(i=0; i<30; i++)
      printf("%d ", lista[i].chiave);
   printf("\n\n");
}

void quicksort(elemento lista[], int primo, int ultimo)
{
/* ordina lista[primo], ..., lista[ultimo] on ordine non
   decrescente in base al campo chiave, lista[primo].chiave Š
   arbitrariamente scelto come chiave pivot. */
   int i, j;
   elemento pivot, temp;

   if(primo < ultimo) {
       i = primo;  j = ultimo + 1;
       pivot = lista[primo];
       do {
    /* ricerca i campi chiave delle sottoliste primo e ultimo,
       scambiando gli elementi fuori posto finchŠ i limiti
       destro e sinistro non si incrociano o coincidano. */
	    do {
		 i++;
	       }  while(lista[i].chiave < pivot.chiave);
	    do {
		 j--;
	       }  while(lista[j].chiave > pivot.chiave);
	    if(i < j)
		SWAP(lista[i], lista[j], temp);
       } while(i < j);
       SWAP(lista[primo], lista[j], temp);
       quicksort(lista, primo, j-1);
       quicksort(lista, j+1, ultimo);
   }
}
