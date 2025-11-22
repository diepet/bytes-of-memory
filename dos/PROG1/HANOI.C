/* Torri di Hanoi */

#include <stdio.h>

void hanoi(int n, char from, char to, char spare);

void main()
{
   int n;
   /* prova funzioni */
   printf("\nInserisci il numero di dischi:");
   scanf("%d", &n);
   printf("Per spostare la torre di %d dischi da 'a' in 'c' utilizzando 'b':\n");
   hanoi(n, 'a', 'c', 'b');
}

void hanoi(int n, char from, char to, char spare)
{
   if(n > 0) {
       hanoi(n-1, from, spare, to);
       printf("Sposta il disco da '%c' a '%c'\n", from, to);
       hanoi(n-1, spare, to, from);
   }
}