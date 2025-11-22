#include <iostream.h>
#include <assert.h>
#include <stdlib.h>

template <class T>
class Array {
public:
	       Array() : ap(0), size(0) { }
	       Array(int dim);
	       Array(int dim, const T &item);
	       Array(const Array<T> &);
	       ~Array() { if(ap) delete [] ap; }
	       operator T* () { return ap; }
	       Array<T>& operator = (const Array<T> &);
	       T& operator [] (int i);
	       T operator [] (int i) const;
	       int Length(void) const { return size; }
	       Array<T>& ModifySize(int dim);
	       friend ostream& operator << (ostream& os, const Array<T> &x);
protected:
	       unsigned int size;
	       T *ap;

	       void verify(int i) const;
};




template <class T>
Array<T>::Array(int dim) : size(dim), ap(new T[dim])
{
   assert(ap);
}

template <class T>
Array<T>::Array(int dim, const T &item) : size(dim), ap(new T[dim])
{
   assert(ap);
   for(int i=0; i<dim; i++) ap[i] = item;
}

template <class T>
Array<T>::Array(const Array<T>& x) : size(x.size), ap(new T[x.size])
{
   assert(ap);
   for(int i=0; i<x.size; i++) ap[i] = x.ap[i];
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
T& Array<T>::operator [] (int i)
{
   verify(i);
   return ap[i];
}

template <class T>
T Array<T>::operator [] (int i) const
{
   verify(i);
   return ap[i];
}

template <class T>
Array<T>& Array<T>::ModifySize(int dim)
{
   if(dim > 0 && dim != size) {
       T *temp = new T[dim];
       assert(temp);
       if(dim < size)
	  for(int i=0; i<dim; i++) temp[i] = ap[i];
       else
	  for(int i=0; i<size; i++) temp[i] = ap[i];
       size = dim;
   }
   return *this;
}

template <class T>
void Array<T>::verify(int i) const
{
   if(i >= size) {
      cerr << "Errore di indicizzazione di un oggetto Array<T>a" << endl;
      exit(-1);
   }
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