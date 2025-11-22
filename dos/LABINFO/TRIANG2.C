# include <stdio.h>

main()
{
   int i, j, k;
   int dim;


   k = 1;
   for(i=10; i>=1; i--)
   {
      for(j=0; j<i; j++)
	 printf(" ");
      for(j=0; j<k; j++)
	 printf("*");
      k+=2;
      printf("\n");
   }
}