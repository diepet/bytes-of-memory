# include <stdio.h>
# include <stdlib.h>

long fattoriale(int);

main()
{
   int n;
   char buffer[10];

   printf("Inserisci un numero che desideri calcolare il fattoriale : ");
   n = atoi(gets(buffer));
   printf("Il fattoriale è %ld", fattoriale(n));
}

long fattoriale(n)
{
   int i;
   long fat;

   fat = 1;
   for(i=1; i<=n; i++)
      fat *= i;

   return(fat);
}