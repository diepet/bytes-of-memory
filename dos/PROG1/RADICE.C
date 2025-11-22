/* 7.8 Ordinamento con radice */

#include <stdio.h>

#define MAX_CIFRE 3 /* numeri tra 0 e 999 */
#define RADICE_SIZE 10

typedef struct list_node *list_pointer;
typedef struct list_node {
	       int chiave[MAX_CIFRE];
	       list_pointer link;
	} list_node;

list_pointer radice_sort(list_pointer ptr);

void main()
{

}

list_pointer radice_sort(list_pointer ptr)
{
/* ordinamento con radice che usa una lista concatenata */
   list_pointer davanti[RADICE_SIZE], dietro[RADICE_SIZE];
   int i, j, cifra;

   for(i = MAX_CIFRE - 1; i >= 0; i--) {
       for(j = 0; j < RADICE_SIZE; j++)
	   davanti[j] = dietro[j] = NULL;
       while(ptr) {
	   cifra = ptr->chiave[i];
	   if(!davanti[cifra])
	      davanti[cifra] = ptr;
	   else
	      dietro[cifra]->link = ptr;
	   dietro[cifra] = ptr;
	   ptr = ptr->link;
       }
/* ristabilisce la lista concatenata
   per il passo successivo */
       ptr = NULL;
       for(j = RADICE_SIZE; j >= 0; j--)
	   if(davanti[j]) {
	       dietro[j]->link = ptr;  ptr = davanti[j];
	   }
   }
   return(ptr);
}