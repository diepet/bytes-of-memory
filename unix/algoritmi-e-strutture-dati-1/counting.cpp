#include <iostream.h>

void counting_sort(int list[], int n, int k);

void main(void)
{
   int vett[] = { 3, 2, 5, 1, 5, 7, 4, 6, 8, 4, 2, 8, 2, 1 };
   int i;

   counting_sort(vett, 14, 8);
   cout << endl;
   for(i=0; i<14; i++) cout << " " << vett[i];
   cout << endl;
}

void counting_sort(int list[], int n, int k)
{
   int *buffer = new int[n];
   int *counter = new int[k+1];
   int i;

   for(i=0; i<=k; i++) counter[i] = 0;
   for(i=0; i<n; i++) counter[list[i]]++;
   for(i=1; i<=k; i++) counter[i] += counter[i-1];
   for(i=n-1; i>=0; i--) buffer[--counter[list[i]]] = list[i];
   for(i=0; i<n; i++) list[i] = buffer[i];
   delete buffer;
   delete counter;
}
