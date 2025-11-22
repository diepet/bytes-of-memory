#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<math.h>
main()
{
 unsigned long num;
 float numf;
 char leggi[5],scelta;
 int vett[32];
 int i,n;
 inizio:
 clrscr();
 printf("inserisci il numero da convertire compreso tra 0 e (2,32)-1: \n\a");
 numf=atof (gets(leggi));
      if((numf>=0)&&(numf<=(pow(2,32)-1)));

	{
	num=numf;
	printf("\nIL NUMERO CONVERTITO IN OTTALE ‚ %lo \n\a",num);
	printf("\nIL NUMERO CONVERTITO IN ESADECIMALE ‚ %lx \n\a",num);

		n=0;
		while((num/2!=0)||((num%2)!=0))
			{
			vett[n]=num%2;
			num=num/2;
			n=n+1;
			}
			printf("il numero convertito in binario\n");
			printf("occupa %d bit ed Š \n",n);
			for(i=n-1;i>=0;i--)
				{
				printf("%d ",vett[i]);
				 }
	   }


getchar();
}