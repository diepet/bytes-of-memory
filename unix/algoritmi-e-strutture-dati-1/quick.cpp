#include <iostream.h>

int partition(int list[], int p, int r);
void quicksort(int list[], int p, int r);
void swap(int &a, int &b);

void main(void)
{
    int i;
    int array[] = { 43, 65, 21, 68, 32, 28, 96, 34 };

    quicksort(array, 0, 7);

    cout << "\n";
    for(i=0; i<8; i++)  cout << array[i] << " ";
    cout << "\n";
}

int partition(int list[], int p, int r)
{
    int x = list[p];
    int i = p - 1, j = r + 1;

    for(;;) {
	       while(list[--j] > x);
	       while(list[++i] < x);
	       if(i < j)
		   swap(list[i], list[j]);
	       else
		   return j;
    }
}

void quicksort(int list[], int p, int r)
{
    if(p < r) {
	int q = partition(list, p, r);
	quicksort(list, p, q);
	quicksort(list, q + 1, r);
    }
}

void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}