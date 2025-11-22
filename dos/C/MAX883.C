/*  QUESTO PROGRAMMA INDIVIDUA,IN UN VETTORE DI NUMERI CASUALI:
    IL NUMERO MAGGIORE,IL NUMERO MINORE E LA POSIZIONE DEI RISPETTIVI NUMERI.
    QUESTO PROGRAMMA ‚ STATO REALIZZATO DAL  GRUPPO Nø4 DELLA 3G INF 16/5/94.
*/


#include<conio.h>
#include <stdio.h>
#include<stdlib.h>
main()
{
int vett[100],i,max,min,y,k;

    clrscr();
    randomize();

    for (i=0;i<100;i++)
	vett[i]=rand();

    printf("IL VETTORE DI NUMERI CASUALI Š :\n\n");
    for (i=0;i<100;i++)

       printf("Nø%d %3d ",i+1,vett[i]);

     min=vett[0];
     max=vett[0];

     for (i=1;i<100;i++)
         {
           if (min>vett[i])
               {
                min=vett[i];
                y=i+1;
               }
           if (max<vett[i])
              {
              max=vett[i];
              k=i+1;
              }

         }
    printf("\n\nIl valore min ‚ %d, nella posizione Nø %d \n",min,y);
    printf("\nIl valore max ‚ %d, nella posizione Nø %d \n",max,k);
getchar();
}