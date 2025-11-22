/* 7.1 La ricerca e la verifica delle liste */

#include <stdio.h>
#include <stdlib.h>

#define FALSE 0
#define TRUE 1
#define MAX_ELEMENTI 100

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))
#define CONFRONTA(x,y) ((x < y) ? -1 : ((x == y) ? 0 : 1))

typedef struct {
		 int chiave;
		 /* altri campi... */
	       }  elemento;

int ricseq(elemento lista[], elemento item, int n);
int ricbin(int lista[], int numric, int n);
void verifica1(elemento lista1[], elemento lista2[], int n, int m);
void verifica2(elemento lista1[], elemento lista2[], int n, int m);
void sort(elemento lista[], int n);

void main()
{
   int i;
   elemento lista[30];
   elemento lista2[30];
   randomize();
   printf("\n\n");
   for(i=0; i<10; i++) {
      lista[i].chiave = rand() % 20;
      lista2[i].chiave = rand() % 20;
   }
   sort(lista, 10);
   sort(lista2, 10);
   printf("Lista 1 : ");
   for(i=0; i<10; i++)   printf("%d ", lista[i].chiave);
   printf("\nLista 2 : ");
   for(i=0; i<10; i++)   printf("%d ", lista2[i].chiave);

   verifica2(lista, lista2, 10, 10);
}

int ricseq(elemento lista[], elemento item, int n)
{
/* effettua le ricerche in un array (lista) che ha n elementi.
   Ritorna i, se lista[i].chiave = item.chiave . Ritorna -1, se
   item non Š nella lista */
   int i;
   lista[n] = item;
   for (i = 0; lista[i].chiave != item.chiave; i++)
     ;
   return ((i < n) ? i : -1);
}

int ricbin(int lista[], int numric, int n)
{
/* ricerca in lista[0], ..., lista[n-1] */
   int primo = 0, ultimo = n-1, mezzo;


   while(primo <= ultimo) {
      mezzo = (primo + ultimo) / 2;
      switch(CONFRONTA(lista[mezzo], numric)) {
	     case -1 : primo = mezzo + 1;
		       break;
	     case  0 : return(mezzo);
	     case  1 : ultimo = mezzo - 1;
      }
   }
   return(-1);
}

void verifica1(elemento lista1[], elemento lista2[], int n, int m)
{
/* confronta due liste non ordinate lista1 e lista2 */
   int i, j;
   int marcato[MAX_ELEMENTI];

   for(i=0; i<m; i++) marcato[i] = FALSE;
   for(i=0; i<n; i++)
      if((j = ricseq(lista2, lista1[i], m)) < 0)
	  printf("\nL'elemento %d non Š in lista2", lista1[i].chiave);
      else
      /* verifica ciascuno degli altri campi di lista1[i]
	 e lista2[j] e segnala le differenze */
	  marcato[j] = TRUE;
   for(i=0; i<m; i++)
      if(!marcato[i])
	  printf("\nL'elemento %d non Š in lista1", lista2[i].chiave);
}

void verifica2(elemento lista1[], elemento lista2[], int n, int m)
{
/* stesso compito di verifica1, ma lista1 e lista2
   sono ordinate */
   int i, j;

   sort(lista1, n);
   sort(lista2, m);
   i = j = 0;
   while(i < n && j < m) {
       if(lista1[i].chiave < lista2[j].chiave) {
	   printf("\nL'elemento %d non Š nella lista 2", lista1[i]);
	   i++;
       }
       else if(lista1[i].chiave == lista2[j].chiave) {
      /* confronta lista1[i] e lista2[j] in ciascuno
	 degli altri campi e segnala le differenze */
	   i++; j++;
       }
       else {
	   printf("\nL'elemento %d non Š nella lista 1", lista2[j]);
	   j++;
       }
   }
   for(; i < n; i++)
       printf("\nL'elemento %d non Š nella lista 2", lista1[i]);
   for(; j < m; j++)
       printf("\nL'elemento %d non Š nella lista 1", lista2[j]);
}

void sort(elemento lista[], int n)
{
/* ordina una lista di n elementi */
   int i, j, min;
   elemento temp;

   for(i=0; i<n-1; i++) {
      min = i;
      for(j=i+1; j<n; j++)
	  if(lista[j].chiave < lista[min].chiave)
	     min = j;
      SWAP(lista[i], lista[min], temp);
   }
}

