/* File : quad.c
   Questo programma visualizza il quadrato di N numeri
*/

# include <stdio.h>

# define N 10

main()
{
   int i;

   for(i=1; i<=N; i++)
      printf("%-3d al quadrato %d\n", i, i*i);
}