#include <iostream.h>
#include <stdlib.h>
#include <assert.h>

template <class T> static inline void prq_swap(T &a, T &b) { T t = a; a = b; b = t; }

enum HeapType { MINHEAP, MAXHEAP };

template <class T>
class Heap {
public:
	     Heap(void) : hp(0), size(0), type(MAXHEAP), len(0) { }
	     Heap(int dim, HeapType t = MAXHEAP);
	     Heap(const Heap<T> &);
	     ~Heap(void);
	     Heap<T>& InitHeap(int dim, HeapType t = MAXHEAP);
	     Heap<T>& ModifySize(int dim);
	     Heap<T>& BuildHeap(HeapType t, const T *arr,int dim);
	     Heap<T>& BuildHeap(HeapType t, const T *arr, int dim, int maxsize);
	     Heap<T>& ModifyType(void);
	     Heap<T>& operator = (const Heap<T> &);
	     int operator == (const Heap<T> &) const;
	     int operator != (const Heap<T> &) const;
	     int Size(void) const { return size; }
	     int NumberElements(void) const { return len; }
	     HeapType Type(void) const { return type; }
	     T Root(void) const { return hp[1]; }
	     Heap<T>& Insert(const T &item);
	     T Extract(void);
	     int Search(const T &item, int from = 1) const;
	     Heap<T>& ModifyKey(const T &item, int pos);
	     Heap<T>& DeleteKey(int pos);
	     T *HeapSort(int &dim);
	     friend ostream& operator << (ostream &, const Heap<T> &);
protected:
	     int size;      // dimensione totale dell'heap
	     T *hp;         // vettore contenente l'heap
	     HeapType type; // tipo dell'heap
	     int len;       // numero degli elementi nell'heap

	     void Heapify(int i);
};

template <class T>
class MaxPqueue : private Heap<T> {
public:
	     MaxPqueue(void) : Heap<T>() { }
	     MaxPqueue(int dim) : Heap<T>(dim) { }
	     MaxPqueue(const MaxPqueue &x) : Heap<T>(x) { }
	     MaxPqueue<T>& InitMaxPqueue(int dim) { InitHeap(dim); return *this; }
	     MaxPqueue<T>& ModifySize(int dim) { Heap<T>::ModifySize(dim); return *this; }
	     int Size(void) const { return size; }
	     int NumberElements(void) const { return len; }
	     T Maximum(void) { return Root(); }
	     MaxPqueue<T>& Insert(const T &item) { Heap<T>::Insert(item); return *this; }
	     T ExtractMax(void) { return Extract(); }
};


template <class T>
class MinPqueue : private Heap<T> {
public:
	     MinPqueue(void) : Heap<T>() { ModifyType(); }
	     MinPqueue(int dim) : Heap<T>(dim, MINHEAP) { }
	     MinPqueue(const MinPqueue &x) : Heap<T>(x) { }
	     MinPqueue<T>& InitMinPqueue(int dim) { InitHeap(dim, MINHEAP); return *this; }
	     MinPqueue<T>& ModifySize(int dim) { Heap<T>::ModifySize(dim); return *this; }
	     int Size(void) const { return size; }
	     int NumberElements(void) const { return len; }
	     T Minimum(void) { return Root(); }
	     MinPqueue<T>& Insert(const T &item) { Heap<T>::Insert(item); return *this; }
	     T ExtractMin(void) { return Extract(); }
};

void main(void)
{
   Heap<int> a(10);
   a.Insert(3).Insert(2);
   Heap<int> b = a;
   cout << b << endl;
}

template <class T>
Heap<T>::Heap(int dim, HeapType t) : size(dim), type(t), len(0)
{
   assert(dim > 0);
   hp = new T[dim + 1];
   assert(hp);
}

template <class T>
Heap<T>::Heap(const Heap<T> &x) : size(x.size), type(x.type), len(x.len),
				  hp(0)
{
   if(x.size > 0) {
     hp = new T[size + 1];
     assert(hp);
     for(int i=1; i<=len; i++) hp[i] = x.hp[i];
   }
}

template <class T>
Heap<T>::~Heap(void)
{
   delete [] hp;
}

template <class T>
Heap<T>& Heap<T>::InitHeap(int dim, HeapType t = MAXHEAP)
{
   assert(dim > 0);
   if(hp == 0) {
       hp = new T[dim + 1];
       assert(hp);
       size = dim;
       len = 0;
       type = t;
   }
   return *this;
}

template <class T>
Heap<T>& Heap<T>::ModifySize(int dim)
{
   assert(dim > 0);

   T *temp = new T[dim + 1];
   int i;

   assert(temp);
   size = dim;
   if(len > dim) len = dim;
   for(i=1; i<=len; i++)  temp[i] = hp[i];
   delete [] hp;
   hp = temp;
   return *this;
}

template <class T>
inline Heap<T>& Heap<T>::BuildHeap(HeapType t, const T *arr,int dim)
{
  return BuildHeap(t, arr, dim, dim);
}


template <class T>
Heap<T>& Heap<T>::BuildHeap(HeapType t, const T *arr, int dim, int maxsize)
{
   if(maxsize < dim) maxsize = dim;
   T *temp = new T[maxsize + 1];
   assert(temp);
   delete [] hp;
   len = dim;
   size = maxsize;
   type = t;
   hp = temp;
   for(int i=1; i<=len; i++) hp[i] = arr[i-1];
   for(i=len/2; i>=1; i--) Heapify(i);
   return *this;
}

template <class T>
Heap<T>& Heap<T>::ModifyType(void)
{
   if(type == MAXHEAP) type = MINHEAP;
   else type = MAXHEAP;

   if(hp != 0)
      for(int i=len/2; i>=1; i--) Heapify(i);

   return *this;
}

template <class T>
Heap<T>& Heap<T>::operator = (const Heap<T> &x)
{
   if(hp == x.hp) return *this;

   int i;

   delete [] hp;
   hp = new T[x.size + 1];
   assert(hp);
   size = x.size;
   len = x.len;
   type = x.type;
   for(i=1; i<=len; i++) hp[i] = x.hp[i];
   return *this;
}

template <class T>
int Heap<T>::operator == (const Heap<T> &x) const
{
   if(type == x.type) {
       if(!hp && !x.hp) return 1;
       else if(hp && x.hp && len == x.len && size == x.size) {
	     for(int i=1; i<=len && hp[i] == x.hp[i]; i++);
	     return i == len + 1;
       } else return 0;
   } else return 0;
}

template <class T>
int Heap<T>::operator != (const Heap<T> &x) const
{
   if(type == x.type) {
       if(!hp && !x.hp) return 0;
       else if(hp && x.hp && len == x.len && size == x.size) {
	     for(int i=1; i<=len && hp[i] == x.hp[i]; i++);
	     return i != len + 1;
       } else return 1;
   } else return 1;
}

template <class T>
Heap<T>& Heap<T>::Insert(const T &item)
{
   if(hp == 0 || len == size) return *this;

   int i = ++len;
   if(type == MAXHEAP) {
      while((i != 1) && (item > hp[i / 2])) {
	 hp[i] = hp[i / 2];
	 i /= 2;
      }
   } else {
      while((i != 1) && (item < hp[i / 2])) {
	 hp[i] = hp[i / 2];
	 i /= 2;
      }
   }
   hp[i] = item;
   return *this;
}

template <class T>
T Heap<T>::Extract(void)
{
   if(hp == 0 || len == 0) {
       cerr << "Error : Extraction in an empty heap" << endl;
       exit(-1);
   }
   T item = hp[1];
   hp[1] = hp[len--];
   Heapify(1);
   return item;
}

template <class T>
int Heap<T>::Search(const T &item, int from) const
{
   assert(from > 0);
   for(int i=from; i<=len; i++)
      if(hp[i] == item) return i;
   return 0;
}

template <class T>
Heap<T>& Heap<T>::ModifyKey(const T &item, int pos)
{
   assert(pos > 0);
   if(hp != 0 && pos <= len) {
       if(type == MAXHEAP) {
	   if(hp[pos] < item) {
	       while((pos != 1) && (item > hp[pos / 2])) {
		  hp[pos] = hp[pos / 2];
		  pos /= 2;
	       }
	       hp[pos] = item;
	   } else {
	       hp[pos] = item;
	       Heapify(pos);
	   }
       } else {
	   if(hp[pos] > item) {
	       while((pos != 1) && (item < hp[pos / 2])) {
		  hp[pos] = hp[pos / 2];
		  pos /= 2;
	       }
	       hp[pos] = item;
	   } else {
	       hp[pos] = item;
	       Heapify(pos);
	   }
      }
   }

   return *this;
}

template <class T>
Heap<T>& Heap<T>::DeleteKey(int pos)
{
   assert(pos > 0);
   if(hp != 0 && pos <= len) {
       hp[pos] = hp[len--];
       Heapify(pos);
   }
   return *this;
}

template <class T>
T* Heap<T>::HeapSort(int &dim)
{
   if(hp != 0 && len > 0) {
       T *temp = new T[len];
       assert(temp);
       dim = len;
       for(int i=len; i>=2; i--) {
	  prq_swap(hp[1], hp[i]);
	  len--;
	  Heapify(1);
       }
       len = 0;
       for(i=0; i<dim; i++)  temp[i] = hp[i+1];
       return temp;
   } else return 0;
}

template <class T>
void Heap<T>::Heapify(int i)
{
    int l = i * 2, r = i * 2 + 1;

    if(type == MAXHEAP) {
      int largest;
      if(l <= len && hp[l] > hp[i])  largest = l;
      else largest = i;
      if(r <= len && hp[r] > hp[largest])  largest = r;
      if(largest != i) {
	 prq_swap(hp[i], hp[largest]);
	 Heapify(largest);
      }
    } else {
      int littlest;
      if(l <= len && hp[l] < hp[i])  littlest = l;
      else littlest = i;
      if(r <= len && hp[r] < hp[littlest])  littlest = r;
      if(littlest != i) {
	 prq_swap(hp[i], hp[littlest]);
	 Heapify(littlest);
      }
    }
}

template <class T>
ostream& operator << (ostream &os, const Heap<T> &x)
{
    os << "L'heap contiene : ";
    for(int i=1; i<=x.len; i++) os << x.hp[i] << ' ';
    os << endl;
    return os;
}