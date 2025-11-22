#include <stdlib.h>
#include <iostream.h>

int Partition(int list[], int p, int r);
int RandomizedPartition(int list[], int p, int r);
int RandomizedSelect(int list[], int p, int r, int i);
int IterRandomizedSelect(int list[], int p, int r, int i);
void Swap(int &a, int &b);

void main(void)
{
   int list[] = { 45, 23, 12, 78, 34, 98, 31, 43 };
   cout << "\n";
   for(int i=1; i<=8; i++)
      cout << "\n" << IterRandomizedSelect(list, 0, 7, i);
}

int Partition(int list[], int p, int r)
{
    int x = list[p];
    int i = p - 1, j = r + 1;

    for(;;) {
	       while(list[--j] > x);
	       while(list[++i] < x);
	       if(i < j)
		   Swap(list[i], list[j]);
	       else
		   return j;
    }
}

int RandomizedPartition(int list[], int p, int r)
{
    int x;
    randomize();
    x = rand() % (r - p + 1) + p;
    Swap(list[p], list[x]);
    return Partition(list, p, r);
}

int RandomizedSelect(int list[], int p, int r, int i)
{
    if(p == r) return list[p];
    int q = RandomizedPartition(list, p, r);
    int k = q - p + 1;
    if(i <= k) return RandomizedSelect(list, p, q, i);
    else return RandomizedSelect(list, q + 1, r, i - k);
}

void Swap(int &a, int &b)
{
   int temp = a;
   a = b;
   b = temp;
}

/* Esercizio 10.1-1 */
int IterRandomizedSelect(int list[], int p, int r, int i)
{
    int k, q;

    while(p != r) {
       q = RandomizedPartition(list, p, r);
       k = q - p + 1;
       if(i <= k)
	  r = q;
       else {
	  p = q + 1;
	  i -= k;
       }
    }
    return list[p];
}
