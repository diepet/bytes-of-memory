#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
main()
{
 int i,n,num,vett[500];
 char leggi[5];

 clrscr();
 printf("\nDammi la grandezza di vett ");
 n=atoi (gets(leggi));
 printf("Dammi i %d valori di vett \n",n);
 for(i=0;i<n;i++)
  {
  vett[i]=atoi (gets(leggi));
  }
 printf("Dammi il numero da ricercare \n");
 num=atoi (gets(leggi));
  for(i=0;i<n;i++)
  {
  if(num!=vett[i]) printf("IL numero non ‚ presente\n");
  else
  if(num==vett[i])
   {
   num=vett[i];
   printf("Il numero ‚ %d \n",num);
   }
 }
  getch();
}