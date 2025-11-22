#include <string.h>
#include <iostream.h>

void swap(char a[], char b[]);
int Parent(int i);
int Left(int i);
int Right(int i);
void Heapify(char *A[], int n, int i);
void BuildHeap(char *A[], int n);
void ExtractMax(char *A[], int &n, char *max);
char **extract_k_max(char *A[], int n, int k);

void main(void)
{
   char *vett[] = { "", "sat", "cat", "bat", "gat", "fat", "mat", "nat" };
   char **kmax = extract_k_max(vett, 7, 4);
   cout << "\n";
   for(int i=0; i<4; i++) cout << "\n" << kmax[i];
}

void swap(char a[], char b[])
{
   char temp[256];
   strcpy(temp, a);
   strcpy(a, b);
   strcpy(b, temp);
}

int Parent(int i)
{
   return i / 2;
}
int Left(int i)
{
   return 2 * i;
}
int Right(int i)
{
   return 2 * i + 1;
}

void Heapify(char *A[], int n, int i)
{
    int largest;
    int l = Left(i), r = Right(i);

    if(l <= n && strcmp(A[l], A[i]) > 0)  largest = l;
    else largest = i;
    if(r <= n && strcmp(A[r], A[largest]) > 0)  largest = r;
    if(largest != i) {
	 swap(A[i], A[largest]);
	 Heapify(A, n, largest);
    }
}

void BuildHeap(char *A[], int n)
{
    for(int i=n/2; i>=1; i--) Heapify(A, n, i);
}

void ExtractMax(char *A[], int &n, char *max)
{
   strcpy(max, A[1]);
   strcpy(A[1], A[n]);
   Heapify(A, --n, 1);
}

char **extract_k_max(char *A[], int n, int k)
{
   char **array = new char *[k];
   char buffer[256];
   int i;

   BuildHeap(A, n);
   for(i=k-1; i>=0; i--) {
      ExtractMax(A, n, buffer);
      array[i] = new char [strlen(buffer) + 1];
      strcpy(array[i], buffer);
   }
   return array;
}
