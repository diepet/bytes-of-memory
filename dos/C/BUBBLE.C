/*
    BUBBLE.CPP ver 1.0
    Questo programma esegue l'ordinamento di un vettore di numeri casuali
    secondo il metodo bubble sort.
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

# define N 100

main()
{
 int vett[N];  /* vettore da ordinare */
 int i,y;      /* indici */
 int swop;     /* variabile temporanea di scambio */

 clrscr();

 for (i=0; i<N; i++)
     vett[i]=rand();

 printf("Vettore non ordinato: \n\n");
 for (i=0; i<N; i++)
     printf(" %8d ",vett[i]);

getchar();

 for (i=0; i<N-1; i++)
     {
     for (y=i+1; y<N; y++)
	 {
	 if (vett[i]>vett[y])
	    {
	     swop=vett[i];
	     vett[i]=vett[y];
	     vett[y]=swop;
	    }
	  }
	}

	printf("\n\nVettore ordinato: \n");
	for  (i=0; i<N; i++)
	     printf(" %8d ",vett[i]);
getchar();
}