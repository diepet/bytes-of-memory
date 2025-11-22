/* 7.9 Ordinamenti con liste e tabelle */

#include <stdio.h>
#include <stdlib.h>

#define SWAP(x,y,temp) ((temp = x), (x = y), (y = temp))

typedef struct {
		 int chiave;
		 int link;
		 int linkb;	/* back link o retro-link */
	       } elemento;

void lista_sort1(elemento lista[], int n, int start);
void lista_sort2(elemento lista[], int n, int start);
void tabella_sort(elemento lista[], int tabella[], int n);

void main()
{
   int temp, min, i, j, tabella[8];
   elemento lista[8];

   randomize();   /* crea una lista casuale e inizializza tabella */
   for(i=0; i<8; i++) {
      lista[i].chiave = rand() % 70;
      tabella[i] = i;
   }

   for(i=0; i<7; i++) {  /* ordina la tabella (non la lista) */
      min = i;
      for(j=i+1; j<8; j++)
	  if(lista[tabella[j]].chiave < lista[tabella[min]].chiave)
	     min = j;
      SWAP(tabella[i], tabella[min], temp);
   }

   /* prova funzioni */
   printf("\nLa lista Š : ");
   for(i=0; i<8; i++) printf("%d ", lista[i].chiave);

   tabella_sort(lista, tabella, 8);

   printf("\nLa lista ordinata con la tabella Š : ");
   for(i=0; i<8; i++) printf("%d ", lista[i].chiave);
   printf("\n");
}

void lista_sort1(elemento lista[], int n, int start)
{
/* start Š un puntatore alla lista di n elementi ordinati,
   collegati insieme dal campo link. Si suppone che linkb sia
   presente in ogni elemento. Gli elementi sono riorganizzati
   in modo che i risultanti elementi lista[0] ... lista[n-1]
   siano consecutivi e ordinati. */
   int i, ultimo, corrente;
   elemento temp;

   ultimo = -1;
   for(corrente = start; lista[corrente].link != -1;
   corrente = lista[corrente].link) {
   /* stabilisce i back link per la lista */
	lista[corrente].linkb = ultimo;
	ultimo = corrente;
   }

   for(i = 0; i < n; i++) {
   /* sposta lista[start] nella posizione i
      mentre mantiene la lista */
	if(i != start) {
	    if(lista[i].link >= 0)
		lista[lista[i].link].linkb = start;
	    lista[lista[i].linkb].link = start;
	    SWAP(lista[i], lista[start], temp);
	}
	start = lista[i].link;
   }
}

void lista_sort2(elemento lista[], int n, int start)
{
/* ordinamento di una lista con un solo campo link */
   int i, prossimo;
   elemento temp;

   for(i = 0; i < n; i++) {
       while(start < i)
	  start = lista[start].link;
       prossimo = lista[start].link;
       if(start != i) {
	  SWAP(lista[i], lista[start], temp);
	  lista[i].link = start;
       }
       start = prossimo;
   }
}

void tabella_sort(elemento lista[], int tabella[], int n)
{
/* riordina  lista[0],...,lista[n-1] in accordo alla sequenza
   lista[tabella[0]],...,lista[tabella[n-1]] */
   int i, corrente, prossimo;
   elemento temp;

   for(i = 0; i < n-1; i++)
      if(i != tabella[i]) {
      /* ciclo non banale che inizia da i */
	  temp = lista[i];
	  corrente = i;
	  do {
	       prossimo = tabella[corrente];
	       lista[corrente] = lista[prossimo];
	       tabella[corrente] = corrente;
	       corrente = prossimo;
	  }  while(tabella[corrente] != i);
	  lista[corrente] = temp;
	  tabella[corrente] = corrente;
      }
}