# include <stdio.h>
# include <conio.h>
# include <stdlib.h>

int main(void)
{
   int num, invnum;
   int digit;
   char buffer[10];

   printf("Inserisci un numero:");
   num = atoi(gets(buffer));

   invnum = 0;
   while(num > 0) {
      digit = num % 10;
      num /= 10;
      invnum *= 10;
      invnum += digit;
   }

   printf("Il numero inverso è %d", invnum);
   return 0;
}