/* File : Listnum.c
   Questo programma visualizza il quadrato, il cubo e la potenza
   elevata a 2 di N numeri    
 */
# include <stdio.h>

# define N 10

main()
{
   int i;
   int pot;

   pot = 1;
   printf("Numero  Quadrato  Cubo  Potenza di 2\n");
   for(i=1; i<=N; i++) {
      pot *= 2;
      printf("%-7d %-9d %-5d %-d\n", i, i*i, i*i*i, pot);
   }
} 