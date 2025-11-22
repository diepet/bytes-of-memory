/* conversione in ottale e esadecimale e binario*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<math.h>
main()
{
 unsigned long c,num;
 char leggi[5],scelta;
 long vett[32];
 int i,n;
 inizio:
 clrscr();
 printf("inserisci il numero da convertire : \a");
 num=atof (gets(leggi));      /* accetta dalla tastiera valori in virgola mobile */
 if((num>0)||(num<(pow(2,32)-1)))
	{
	c=num;
	printf("\n\nIL NUMERO CONVERTITO IN OTTALE ‚ %lo \n\a",c);
	printf("\nIL NUMERO CONVERTITO IN ESADECIMALE ‚ %lX \n\a",c);

		n=0;
		while((num/2!=0)||((num%2)!=0))
			{
			vett[n]=num%2;
			num=num/2;
			n++;
			}
			printf("il numero convertito in binario\n");
			printf("occupa %d bit ed Š \n",n);
			for(i=n-1;i>=0;i--)
				printf("%d ",vett[i]);
	    }
getchar();

}