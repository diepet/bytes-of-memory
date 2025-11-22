#include <iostream.h>

void swap(int &a, int &b);
int Parent(int i);
int Left(int i);
int Right(int i);
void Heapify(int A[], int n, int i);
void BuildHeap(int A[], int n);
void HeapSort(int A[], int n);
void Insert(int A[], int &n, int key);
int ExtractMax(int A[], int &n);

void Heapify_iter(int A[], int n, int i);
void HeapIncreaseKey(int A[], int i, int k);
void HeapDelete(int A[], int &n, int i);

int Children(int i, int d, int m);
int ParentD(int i, int d);
int Heap_D_ExtractMax(int A[], int &n, int d);
void HeapifyD(int A[], int n, int d, int i);
int Max(int A[], int p, int r);
void HeapInsertD(int A[], int &n, int d, int key);
void Heap_D_IncreaseKey(int A[], int d, int i, int k);

void main(void)
{
    int vett[] = { 0, 45, 32, 53, 12, 45, 23, 76, 34 };
    int i;

    HeapSort(vett, 8);
    cout << "\n";
    for(i=1; i<=8; i++)  cout << vett[i] << " ";
    cout << "\n";
}

void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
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

void Heapify(int A[], int n, int i)
{
    int largest;
    int l = Left(i), r = Right(i);

    if(l <= n && A[l] > A[i])  largest = l;
    else largest = i;
    if(r <= n && A[r] > A[largest])  largest = r;
    if(largest != i) {
	 swap(A[i], A[largest]);
	 Heapify(A, n, largest);
    }
}

void BuildHeap(int A[], int n)
{
    for(int i=n/2; i>=1; i--) Heapify(A, n, i);
}

void HeapSort(int A[], int n)
{
    BuildHeap(A, n);
    for(int i=n; i>=2; i--) {
       swap(A[1], A[i]);
       n--;
       Heapify(A, n, 1);
    }
}

void Insert(int A[], int &n, int key)
{
    int i;

    i = ++n;
    while((i != 1) && (key > A[Parent(i)])) {
	A[i] = A[Parent(i)];
	i = Parent(i);
    }
    A[i] = key;
}

int ExtractMax(int A[], int &n)
{
    int max = A[1];
    A[1] = A[n--];
    Heapify(A, n, 1);
    return max;
}


/* Esercizio 7.2-4 */
void Heapify_iter(int A[], int n, int i)
{
    int l = Left(i), r = Right(i);
    int largest;

    do {
	 if(l <= n && A[l] > A[i])  largest = l;
	 else largest = i;
	 if(r <= n && A[r] > A[largest])  largest = r;
	 if(largest != i) {
	    swap(A[i], A[largest]);
	    i = largest;
	 }
    } while(largest != i);
}

/* Esercizio 7.5-4 */
void HeapIncreaseKey(int A[], int i, int k)
{
    if(A[i] < k) {
	while(i > 1 && k > Parent(i)) {
	    A[i] = A[Parent(i)];
	    i = Parent(i);
	}
	A[i] = k;
    }
}

/* Esercizio 7.5-5 */
void HeapDelete(int A[], int &n, int i)
{
    A[i] = A[n--];
    Heapify(A, n, i);
}

/* Problema 1.2 a) */
int Children(int i, int d, int m)
{
    return d * (i - 1) + m + 1;
}
int ParentD(int i, int d)
{

}

/* Problema 1.2 c) */
int Heap_D_ExtractMax(int A[], int &n, int d)
{
    int max = A[1];
    A[1] = A[n--];
    HeapifyD(A, n, d, 1);
    return max;
}
void HeapifyD(int A[], int n, int d, int i)
{
    int first = Children(i, d, 1);
    int last = Children(i, d, d);
    int max_children;

    if(first <= n) {
       if(last < n)  max_children = Max(A, first, last);
       else max_children = Max(A, first, n);
       if(A[max_children] > A[i]) {
	    swap(A[max_children], A[i]);
	    HeapifyD(A, n, d, max_children);
       }
    }
}
int Max(int A[], int p, int r)
{
    int max = p;
    for(int i=p; i<=r; i++)
       if(A[max] < A[i]) max = i;
    return max;
}

/* Problema 7.2 d) */
void HeapInsertD(int A[], int &n, int d, int key)
{
    int i;

    i = ++n;
    while((i != 1) && (key > A[ParentD(i, d)])) {
	A[i] = A[ParentD(i, d)];
	i = ParentD(i, d);
    }
    A[i] = key;
}

/* Problema 7.2 e) */
void Heap_D_IncreaseKey(int A[], int d, int i, int k)
{
    if(A[i] < k) {
	while(i > 1 && k > ParentD(i, d)) {
	    A[i] = A[ParentD(i, d)];
	    i = ParentD(i, d);
	}
	A[i] = k;
    }
}