/*
  DATO UN VETTOERE DI 3000 ELEMENTI INTERI CASUALI COPIARE
  IN UN SECONDO VETTORE TUTTI I VALORI CHE RISULTANO MINORI
  DI 2000 E MAGGIORI DI 12000
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<math.h>

#define  N 30
#define  M 30

main()
{
   int vett[N],vett1[M],i,j;

   clrscr();
   randomize();

   for (i=0;i<N;i++) vett[i]=rand();   /* genera il vettore di numeri casuali*/

   printf("\n\aIl vettore di numeri casuali Š\n\n");
   for (i=0;i<N;i++) printf(" %8d ",vett[i]);  /* stampa il vettore di numeri casuali*/

   for(i=0;i<M;i++) vett1[i]=0; /* azzera il vattore vatt1[M] */

   j=0;
   for (i=0;i<N;i++)
      {
       if ((vett[i] < 2000)||(vett[i] > 12000))
	  {
	   vett1[j]=vett[i];
	   j++;
	  }
       }

   printf("\n\n\aIL vettore di numeri minori di 2000 o maggiori di 12000 Š\n\n");
   for (i=0;i<M;i++) printf(" %8d ",vett1[i]);  /* stampa i numari     */
						/* minori di 2000      */
						/* o maggiori di 12000 */

getchar();
}