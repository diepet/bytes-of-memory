/* 7.3 Ordinamento per inserzione */

#include <stdio.h>
#include <stdlib.h>

#define CONFRONTA(x,y) ((x < y) ? -1 : ((x == y) ? 0 : 1))

typedef struct {
		 int chiave;
		 /* altri campi... */
	       } elemento;

void sort_inserzione(elemento lista[], int n);
void sort_inserzione_bin(elemento lista[], int n);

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
   sort_inserzione(lista, 30);
   printf("\n\nLa lista ordinata per inserzione Š : ");
   for(i=0; i<30; i++)
      printf("%d ", lista[i].chiave);
   printf("\n");
}

void sort_inserzione(elemento lista[], int n)
{
/* effettua un ordinamento per inserzione nella lista */
   int i, j;
   elemento prossimo;

   for(i = 1; i < n; i++) {
       prossimo = lista[i];
       for(j = i-1; j >= 0 &&
	    prossimo.chiave < lista[j].chiave; j--)
	  lista[j+1] = lista[j];
       lista[j+1] = prossimo;
   }
}

void sort_inserzione_bin(elemento lista[], int n)
{
/* effettua un ordinamento per inserzione nella lista */
   int i, j;
   elemento prossimo;
   int primo = 0, ultimo = 0, mezzo;

   for(i = 1; i < n; i++) {
       prossimo = lista[i];
       primo = 0;  ultimo = i - 1;
       while(primo <= ultimo) {
	   mezzo = (primo + ultimo) / 2;
	   switch(CONFRONTA(lista[mezzo].chiave, prossimo.chiave)) {
		case -1 : primo = mezzo + 1;
			  break;
		default : ultimo = mezzo - 1;
	   }
       }
       for(j = i-1; j >= mezzo; j--)
	  lista[j+1] = lista[j];
       lista[mezzo] = prossimo;
   }
}
