#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main()
{
clrscr();
int i;
unsigned long int vett[10]={100000,50000,10000,5000,2000,1000,500,200,100,50};
char leggi[20];
unsigned long int money,pay,rest;
int div,a;

 printf("La somma da pagare Š œ\a");
 pay=atol (gets(leggi));

 imp:

 printf("\nL' importo Š di œ\a");
 money=atol (gets(leggi));

 rest = money - pay;
 if (rest < 0)
    {
     printf("\a          LA CASSA NON PUO CANBIARE !!!!\a");
     goto imp;
    }
 printf("\nIl resto Š di œ%ld\n ",rest);
 if (rest==0) printf("\nLa cassa ti dara' 0œ!!\a");
   else
   for (i=0;i<9;i++)
     {
      if (rest!=vett[i])
       {
	div=rest%vett[i+1];
	a=rest/vett[i+1];
	printf("\nLa cassa ti dara'  O   %5dœ   Nø%5d   %5ldœ ",div,a,vett[i+1]);
       }
     }


getchar();
}