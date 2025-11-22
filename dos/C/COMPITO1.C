/*
  COMPITO1.CPP ver 1.0
  REALIZZATO DA CIAVOLINO B. F.
  Questo programma esegue la fusione di due vettori alternandone
  i valori nel vettore risultante.
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

# define N 20    /* N Š una costante*/

main()
{
    int vett1[N], vett2[N], vett3[N];    /* dichiarazione di vettori interi di N elementi*/
    int i, y, k;

    clrscr(); /* pulisci schermo*/

    vett1[0] = 1;
    vett1[1] = 1;
    for (i=2; i<N; i++)                   /* fibonacci */
	{
	 k=0;
	 for (y=i-2; y<i; y++)
	     {
	      k = vett1[y]+k;
	      vett1[i] = k;
	     }
	}

    printf("Il vettore di fibonacci Š:\n\n");         /* stampa*/
    for (i=0; i<N; i++)
	printf(" %6d ",vett1[i]);


    printf("\n\nIl vettore di numeri causali Š:\n\n");
    for (i=0; i<N; i++)                   /* casuali */
	{
	 vett2[i]=rand()%100+100;    /* numeri da 99 a 200*/
	 printf(" %6d ",vett2[i]);
	}

     y = 0;
     for (i=0; i<N*2; i=i+2)              /*vettore unione*/
	 {
	  vett3[i]=vett1[y];
	  vett3[i+1]=vett2[y];
	  y++;
	 }

     printf("\n\nIl vettore ottenuto alternando i valori dei vettori precedenti Š:\n\n");
     for (i=0; i<N*2; i++)
	 printf(" %6d ",vett3[i]);

getchar();  /* ferma schermo*/
}