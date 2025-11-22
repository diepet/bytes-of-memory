#include <iostream.h>

template <class T>
void Ordina(T list[], int p, int r,
	    void (*f_ord)(T [], int, int, int (*)(T, T)),
	    int (*f_conf)(T, T));

template <class T>
int Crescente(T a, T b);

template <class T>
int Partition(T list[], int p, int r, int (*f_conf)(T, T));
template <class T>
void Quicksort(T list[], int p, int  r, int (*f_conf)(T, T));

template <class T>
void Swap(T &a, T &b);

void main(void)
{
    int vett[] = { 34, 12, 56, 32, 87, 23, 12, 85, 3 };
    int i;
    int (*f)(int, int);
    f = Crescente;
    Quicksort(vett, 0, 8, f);
//    ordina(vett, 0, 8, quicksort, crescente);
    cout << "\n\n";
    for(i=0; i<=8; i++) cout << vett[i] << " ";
}

template <class T>
void Ordina(T list[], int p, int r,
	    void (*f_ord)(T [], int, int, int (*)(T, T)),
	    int (*f_conf)(T, T))
{
    f_ord(list, p, r, f_conf);
}

template <class T>
int Crescente(T a, T b)
{
    return (a < b) ? -1 : ((a == b) ? 0 : 1);
}

template <class T>
int Partition(T list[], int p, int r, int (*f_conf)(T, T))
{
    int x = list[p];
    int i = p - 1, j = r + 1;

    for(;;) {
	       while(f_conf(list[--j], x) > 0);
	       while(f_conf(list[++i], x) < 0);
	       if(i < j)
		   Swap(list[i], list[j]);
	       else
		   return j;
    }
}

template <class T>
void Quicksort(T list[], int p, int r, int (*f_conf)(T, T))
{
    if(p < r) {
	int q = Partition(list, p, r, f_conf);
	Quicksort(list, p, q, f_conf);
	Quicksort(list, q + 1, r, f_conf);
    }
}

template <class T>
void Swap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}