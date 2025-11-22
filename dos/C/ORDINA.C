#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define N 30

main()
{
	int i;         /*     i= indice del vettore                 */
	int vett[N];   /*     vett[N]= vettore di numeri casuali    */
	int p;         /*     p= variabile                          */
	int temp;      /*     temp= variabile per lo scambio        */
	int m;
	int j;
	randomize;
	clrscr();


	printf("             PROGRAMMA REALIZZATO DAL GRUPPO:       \n  ");

	printf("                   N 4  CLASSE 3g inf.     \n\n    ");



printf("VETTORE NON ORDINATO:\n\n");

	for(i=0;i<N;i++)
	{
	  vett[i]=rand();
	  printf(" %8d ",vett[i]);
	}

	for(i=0;i<=N-2;i++)
	{
	 p=i+1;
	 m=vett[i+1];
		 for(j=i+2;j<=N-1;j++)
			if(m>vett[j])
			{
			 m=vett[j];
			 p=j;
			}

		 if(vett[p]<vett[i])
			{
			 temp=vett[p];
			 vett[p]=vett[i];
			 vett[i]=temp;
		       }
	}
printf("\n    VETTORE ORDINATO:\n\n");

	for(i=0;i<N;i++)
	{
	  printf(" %8d ",vett[i]);
	}

   getchar();
}