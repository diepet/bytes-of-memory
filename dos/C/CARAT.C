#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>

main()
{
  int i,n,vett[5];
  int somma;
  char car[5][80];
    clrscr();
    for(i=0;i<5;i++) vett[i]=0;
    printf("inserire il testo da elaborare \n");
    for(n=0;n<5;n++)
       gets(car[n]);
    for (i=0; i<5; i++)
    {
     for (n=0; n<strlen(car[i]); n++)
	if ((car[i][n]>47) && (car[i][n]<58))
	  {
		    printf("%c",car[i][n]);
		    vett[i]=vett[i]+car[i][n];
	  }
	printf("\n");
    }
		    somma=vett[0]+vett[1]+vett[2]+vett[3]+vett[4];
		    printf("\nLa somma dei numeri delle stringhe Š:%d",somma);
     getch();
     return(0);
}