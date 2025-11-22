#include <iostream.h>
#include <assert.h>
#include <stdlib.h>

template <class T> static inline void arr_swap(T &a, T &b) { T t = a; a = b; b = t; }

template <class T>
class Array {
public:
	       Array() : ap(0), size(0) { }
	       Array(int dim);
	       Array(int dim, const T &item);
	       Array(const T *arr, int n);
	       Array(const Array<T> &);
	       ~Array() { if(ap) delete [] ap; }
	       operator T* () { return ap; }
	       Array<T>& operator = (const Array<T> &);
	       Array<T>& operator += (const Array<T> &);
	       T& operator [] (int i);
	       T operator [] (int i) const;
	       int operator == (const Array<T> &) const;
	       int operator != (const Array<T> &) const;
	       int Length(void) const { return size; }
	       Array<T>& Copy(const T *arr, int n);
	       Array<T>& ModifySize(int dim);
	       Array<T>& Reverse(void);
	       Array<T>& Sort(void) { return Sort(0, size - 1); }
	       Array<T>& Sort(int p, int r);
	       Array<T>& Sort(void (*fs)(T *, int, int));
	       Array<T>& Sort(void (*fs)(T *, int, int,
			      int (*)(const T &, const T &)),
			      int (*fc)(const T &, const T &));
	       int Partition(int p, int r);
	       int RandomizedPartition(int p, int r);
	       Array<T>& QuickSort(void) { return QuickSort(0, size - 1); }
	       Array<T>& QuickSort(int p, int r);
	       friend ostream& operator << (ostream& os, const Array<T> &x);
protected:
	       int size;
	       T *ap;

	       int ErrorIndex(void) const;
};

void main(void)
{
   Array<char> arr(10, 'a');
   cout << arr[2] << endl;
   cout << arr << endl;
}

template <class T>
Array<T>::Array(int dim) : size(dim), ap(new T[dim])
{
   assert(ap && dim > 0);
}

template <class T>
Array<T>::Array(int dim, const T &item) : size(dim), ap(new T[dim])
{
   assert(ap && dim > 0);
   for(int i=0; i<dim; i++) ap[i] = item;
}

template <class T>
Array<T>::Array(const T *arr, int n) : size(n), ap(new T[n])
{
   assert(ap && n > 0);
   for(int i=0; i<n; i++) ap[i] = arr[i];
}

template <class T>
Array<T>::Array(const Array<T>& x) : size(x.size), ap(0)
{
   if(x.size > 0) {
      ap = new T[x.size];
      assert(ap);
      for(int i=0; i<x.size; i++) ap[i] = x.ap[i];
   }
}

template <class T>
Array<T>& Array<T>::operator = (const Array<T> &x)
{
   if(ap == x.ap) return *this;
   if(ap) delete [] ap;
   ap = new T[x.size];
   assert(ap);
   for(int i=0; i<x.size; i++) ap[i] = x.ap[i];
   size = x.size;
   return *this;
}

template <class T>
Array<T>& Array<T>::operator += (const Array<T> &x)
{
   if(x.ap) {
       int i, j;
       T *temp = new T[size + x.size];
       for(i=0; i<size; i++) temp[i] = ap[i];
       for(j=0; j<x.size; j++) temp[i++] = x.ap[j];
       if(ap) delete [] ap;
       ap = temp;
       size += x.size;
   }
   return *this;
}

template <class T>
inline T& Array<T>::operator [] (int i)
{
   return (ap && i >=0 && i < size) ? ap[i] : (ErrorIndex(), ap[size]);
}

template <class T>
inline T Array<T>::operator [] (int i) const
{
   return (ap && i >=0 && i < size) ? ap[i] : (ErrorIndex(), ap[size]);
}

template <class T>
int Array<T>::operator == (const Array<T> &x) const
{
   if(!ap && !x.ap) return 1;
   if(size == x.size && ap && x.ap) {
       for(int i = 0; i<size && ap[i] == x.ap[i]; i++);
       return i == size;
   } else return 0;
}

template <class T>
int Array<T>::operator != (const Array<T> &x) const
{
   if(!ap && !x.ap) return 0;
   if(size == x.size && ap && x.ap) {
       for(int i = 0; i<size && ap[i] == x.ap[i]; i++);
       return i != size;
   } else return 1;
}

template <class T>
Array<T>& Array<T>::Copy(const T *arr, int n)
{
   delete [] ap;
   assert(n > 0);
   ap = new T[n];
   assert(ap);
   size = n;
   for(int i=0; i<n; i++) ap[i] = arr[i];
   return *this;
}

template <class T>
Array<T>& Array<T>::ModifySize(int dim)
{
   if(dim > 0 && dim != size) {
       T *temp = new T[dim];
       assert(temp);
       int sup = (dim < size) ? dim : size;
       for(int i=0; i<sup; i++) temp[i] = ap[i];
       size = dim;
       delete [] ap;
       ap = temp;
   }
   return *this;
}

template <class T>
Array<T>& Array<T>::Reverse(void)
{
   if(ap)
      for(int i=0; i<size/2; i++)
	 arr_swap(ap[i], ap[size - 1 - i]);
   return *this;
}

template <class T>
Array<T>& Array<T>::Sort(int p, int r)
{
   int i, j;
   T next;

   assert(p >= 0 && p < size && r >= 0 && r < size);

   for(i = p + 1; i <= r; i++) {
       next = ap[i];
       for(j = i-1; j >= p && next < ap[j]; j--)
	  ap[j + 1] = ap[j];
       ap[j + 1] = next;
   }

   return *this;
}

template <class T>
Array<T>& Array<T>::Sort(void (*fs)(T *, int, int))
{
   fs(ap, 0, size - 1);
   return *this;
}

template <class T>
Array<T>& Array<T>::Sort(void (*fs)(T *, int, int, int (*)(const T &,
			 const T &)), int (*fc)(const T &, const T &))
{
   fs(ap, 0, size - 1, fc);
   return *this;
}

template <class T>
int Array<T>::Partition(int p, int r)
{
   T x = ap[p];
   int i = p - 1, j = r + 1;

   assert(p >= 0 && p < size && r >= 0 && r < size);

   for(;;) {
      while(ap[--j] > x);
      while(ap[++i] < x);
      if(i < j)
	 arr_swap(ap[i], ap[j]);
      else
	 return j;
   }
}

template <class T>
int Array<T>::RandomizedPartition(int p, int r)
{
   assert(p >= 0 && p < size && r >= 0 && r < size);
   int temp = rand() % (r - p + 1) + p;
   arr_swap(ap[p], ap[temp]);
   return Partition(p, r);
}

template <class T>
Array<T>& Array<T>::QuickSort(int p, int r)
{
   if(p < r) {
       while(p < r) {
	   int q = RandomizedPartition(p, r);
	   if(q - p + 1 < r - q) {
	       QuickSort(p, q);
	       p = q + 1;
	   } else {
	       QuickSort(q + 1, r);
	       r = q;
	   }
       }
   }
   return *this;
}

template <class T>
ostream& operator << (ostream& os, const Array<T> &x)
{
   os << "< ";
   for(int i=0; i<x.size; i++)
       os << x.ap[i] << ' ';
   os << '>' << endl;
   return os;
}

template <class T>
int Array<T>::ErrorIndex(void) const
{
   cerr << "Error : Index of an Array mistaken" << endl;
   exit(-1);
   return 0;
}