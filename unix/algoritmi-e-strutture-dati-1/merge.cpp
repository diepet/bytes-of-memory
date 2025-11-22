#include <iostream.h>

typedef int T;

void merge_sort(T list[], int first, int last);
void merge(T list[], int first, int middle, int last);

void main(void)
{
  int vett[] = { 5, 2, 1, 8, 1, 5, 3, 2, 8, 9 };
  int i;

  cout << endl;
  for(i=0; i<10; i++) cout << " " << vett[i];
  cout << endl;
  merge_sort(vett, 0, 9);
  for(i=0; i<10; i++) cout << " " << vett[i];
  cout << endl;
}

void merge_sort(T list[], int first, int last)
{
   if(first < last) {
      int middle = (first + last) / 2;
      merge_sort(list, first, middle);
      merge_sort(list, middle + 1, last);
      merge(list, first, middle, last);
   }
}

void merge(T list[], int first, int middle, int last)
{
   int h = first, i = 0, j = middle + 1, k;
   T *buffer = new T[last - first + 1];

   while(h <= middle && j <= last)
      if(list[h] <= list[j])  buffer[i++] = list[h++];
      else buffer[i++] = list[j++];
   if(h > middle) for(k=j; k<=last; k++) buffer[i++] = list[k];
   else for(k=h; k<=middle; k++) buffer[i++] = list[k];

   for(k=0; k<=last-first+1; k++) list[first+k] = buffer[k];

   delete buffer;
}
