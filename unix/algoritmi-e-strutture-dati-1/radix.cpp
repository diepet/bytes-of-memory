#include <iostream.h>

struct archivio {
		  char elementi[8];
		};

void classifica(archivio lista[], int n);
void counting_sort(archivio lista[], int n, int k, int digit, int modo);

void main(void)
{
  int i, j;
  archivio lista[7];
  char vett[7][8] =  { { 4, 3, 5, 6, 7, 6, 2, 3 },
		       { 4, 8, 9, 3, 7, 6, 1, 8 },
		       { 5, 0, 0, 0, 7, 6, 2, 5 },
		       { 3, 7, 1, 2, 7, 5, 2, 4 },
		       { 4, 2, 0, 9, 7, 6, 3, 0 },
		       { 6, 4, 3, 2, 8, 0, 2, 1 },
		       { 4, 3, 9, 0, 7, 6, 1, 8 } };
  for(i=0; i<7; i++)
     for(j=0; j<8; j++)
	    lista[i].elementi[j] = vett[i][j];

  classifica(lista, 7);

  for(i=0; i<7; i++) {
     for(j=0; j<8; j++)
	    cout << (int) lista[i].elementi[j] << " ";
     cout << "\n";
  }
}

void classifica(archivio lista[], int n)
{
   int digit[8] = { 3, 2, 1, 0, 7, 6, 5, 4 };
   int modo[8]  = { 0, 0, 0, 0, 1, 1, 0, 0 };
   for(int i=0; i<8; i++)   counting_sort(lista, n, 9, digit[i], modo[i]);
}

void counting_sort(archivio lista[], int n, int k, int digit, int modo)
{
   archivio *buffer = new archivio[n];
   int *counter = new int[k+1];
   int i;

   for(i=0; i<=k; i++) counter[i] = 0;
   for(i=0; i<n; i++) counter[lista[i].elementi[digit]]++;
   if(modo == 0)
      for(i=1; i<=k; i++) counter[i] += counter[i-1];
   else
      for(i=k-1; i>=0; i--) counter[i] += counter[i+1];
   for(i=n-1; i>=0; i--) buffer[--counter[lista[i].elementi[digit]]] = lista[i];
   for(i=0; i<n; i++) lista[i] = buffer[i];
   delete buffer;
   delete counter;
}