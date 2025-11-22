# include <stdio.h>

main()
{
   int fib, fib1, fib2;
   int i;

   fib1 = 0;
   fib2 = 1;
   printf("%d\n", fib1);
   printf("%d\n", fib2);
   for(i=0; i<10; i++) {
      fib = fib1 + fib2;
      printf("%-6d\n", fib);
      fib1 = fib2;
      fib2 = fib;
   }            
}