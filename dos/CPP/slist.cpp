#include <stdlib.h>
#include <iostream.h>
#include <assert.h>

typedef void *slist_node;

template <class T>
class Snode {
protected:
	     friend class Slist <T>;
	     friend ostream& operator << (ostream& os, const Slist<T> &l);

	     T item;
	     Snode *link;
	     Snode(const T &init_item, Snode *init_link = 0) :
		   item(init_item), link(init_link)
	     {   }
};

template <class T>
class Slist {
public:
	     Slist(void) : ptr(0), ptr_to_end(0), size(0) {  }
	     Slist(const Slist<T> &l);
	     Slist(const T &x);
	     ~Slist(void) { DeleteAll(); }
	     friend ostream& operator << (ostream& os, const Slist<T> &l);
	     Slist& operator << (const T &item);
	     Slist& operator >> (const T &item);
	     Slist<T>& operator = (const Slist<T> &l);
	     Slist<T>& operator += (const Slist<T> &l);
	     int operator == (const Slist<T> &l) const;
	     int operator != (const Slist<T> &l) const;
	     int IsEmpty(void) const { return ptr == 0; }
	     Slist<T>& Push(const T &item);
	     Slist<T>& Append(const T &item);
	     T Pop(void);
	     Slist<T>& DeleteAll(void);
	     int Length(void) const { return size; }
	     slist_node First(void) const { return ptr; }
	     slist_node Last(void) const { return ptr_to_end; }
	     T Contents(slist_node p) const;
	     T& operator [] (slist_node p);
	     T operator [] (slist_node p) const;
	     slist_node Succ(slist_node p) const;
	     Slist<T>& Insert(slist_node p, const T &item);
	     T Delete(slist_node p);
	     T Delete(slist_node trail, slist_node p);
	     slist_node Search(const T &item) const;
	     slist_node Search(slist_node start, const T &item) const;
	     slist_node SearchTrail(const T &item) const;
	     slist_node SearchTrail(slist_node start, const T &item) const;
protected:
	     Snode<T> *ptr;
	     Snode<T> *ptr_to_end;
	     int size;
};

template <class T>
class Stack : private Slist<T> {
public:
	     Stack(void) : Slist<T>() {  }
	     Stack(const Slist<T> &l) : Slist<T>(l) { }
	     Stack(T x) : Slist<T>(x) { }
	     Stack<T>& Push(const T &item) { Slist<T>::Push(item); return *this; }
	     T Pop(void) { return Slist<T>::Pop(); }
	     int IsEmpty(void) { return Slist<T>::IsEmpty(); }
	     int Length(void) { return Slist<T>::Length(); }
};

void main(void)
{
   Slist<char> x, y;
   x << 65 << 'b' << 'c' << 'd';
   slist_node n = x.Search('c');
   x.Delete(n);
   cout << x.Length() << ' ' << y.Length() << endl;
   cout << (x != y) << endl;
   cout << "La lista contiene : " << x << endl;
   cout << "La lista contiene : " << y << endl;
}

template <class T>
Slist<T>::Slist(const Slist<T> &l) : ptr(0), ptr_to_end(0), size(0)
{
   for(Snode<T> *temp = l.ptr; temp; temp = temp->link)
      Append(temp->item);
}

template <class T>
Slist<T>::Slist(const T &x) : size(1), ptr(new Snode<T>(x))
{
   assert(ptr);
   ptr_to_end = ptr;
}

template <class T>
ostream& operator << (ostream& os, const Slist<T> &l)
{
   Snode<T> *temp = l.ptr;

   os << '<';
   while(temp) {
      os << " " << temp->item;
      temp = temp->link;
   }
   os << " >";
   return os;
}

template <class T>
Slist<T>& Slist<T>::operator = (const Slist<T> &l)
{
   if(ptr == l.ptr) return *this;
   DeleteAll();
   for(Snode<T> *temp = l.ptr; temp; temp = temp->link)
      Append(temp->item);
   return *this;
}

template <class T>
Slist<T>& Slist<T>::operator += (const Slist<T> &l)
{
   for(Snode<T> *temp = l.ptr; temp; temp = temp->link)
      Append(temp->item);
   return *this;
}

template <class T>
int Slist<T>::operator == (const Slist<T> &l) const
{
   if(!ptr && !l.ptr) return 1;
   else if(size == l.size) {
       Snode<T> *a = ptr, *b = l.ptr;
       while(a && a->item == b->item) {
	    a = a->link;
	    b = b->link;
       }
       return a == 0;
   } else return 0;
}

template <class T>
int Slist<T>::operator != (const Slist<T> &l) const
{
   if(!ptr && !l.ptr) return 0;
   else if(size == l.size) {
       Snode<T> *a = ptr, *b = l.ptr;
       while(a && a->item == b->item) {
	    a = a->link;
	    b = b->link;
       }
       return a != 0;
   } else return 1;
}


template <class T>
Slist<T>& Slist<T>::operator << (const T &item)
{
   return Append(item);
}

template <class T>
Slist<T>& Slist<T>::operator >> (const T &item)
{
   return Push(item);
}

template <class T>
Slist<T>& Slist<T>::Push(const T &item)
{
   Snode<T> *node = new Snode<T>(item, ptr);
   assert(node != 0);
   if(IsEmpty()) ptr_to_end = node;
   ptr = node;
   size++;
   return *this;
}

template <class T>
Slist<T>& Slist<T>::Append(const T &item)
{
   Snode<T> *node = new Snode<T>(item);
   assert(node != 0);
   if(!IsEmpty()) {
       ptr_to_end->link = node;
   } else {
       ptr = node;
   }
   ptr_to_end = node;
   size++;
   return *this;
}

template <class T>
T Slist<T>::Pop(void)
{
   T item;
   if(!IsEmpty()) {
      Snode<T> *temp = ptr;
      item = temp->item;

      ptr = ptr->link;
      delete temp;
      size--;
   } else {
      cerr << "Error : Extraction in an empty single linked list" << endl;
      exit(-1);
   }
   return item;
}

template <class T>
Slist<T>& Slist<T>::DeleteAll(void)
{
   Snode<T> *temp;
   while(ptr) {
     temp = ptr;
     ptr = ptr->link;
     delete temp;
   }
   ptr_to_end = 0;
   size = 0;
   return *this;
}


template <class T>
inline T Slist<T>::Contents(slist_node p) const
{
   assert(p);
   return * (T*) p;
}

template <class T>
inline T& Slist<T>::operator [] (slist_node p)
{
   assert(p);
   return * (T*) p;
}

template <class T>
T Slist<T>::operator [] (slist_node p) const
{
   assert(p);
   return * (T*) p;
}

template <class T>
inline slist_node Slist<T>::Succ(slist_node p) const
{
   if(p) return ((Snode<T>*) p)->link;
   else return 0;
}

template <class T>
Slist<T>& Slist<T>::Insert(slist_node p, const T &item)
{
   assert(p);
   Snode<T> *pn = (Snode<T>*) p;
   Snode<T> *node = new Snode<T>(item, pn->link);
   assert(node);
   if(pn == ptr_to_end) ptr_to_end = node;
   pn->link = node;
   size++;
   return *this;
}

template <class T>
T Slist<T>::Delete(slist_node p)
{
   assert(p);
   Snode<T> *trail;
   if(!IsEmpty()) {
       if(p == ptr) return Pop();
       else {
	      Snode<T> *temp = (Snode<T>*) p;
	      trail = ptr;
	      while(trail->link != temp)  trail = trail->link;
       }
   } else {
       cerr << "Error : Cancellation in an empty single linked list" << endl;
       exit(-1);
   }
   return Delete(trail, p);
}

template <class T>
T Slist<T>::Delete(slist_node trail, slist_node p)
{
   assert(p); assert(trail);
   Snode<T> *temp = (Snode<T>*) p, *temp_trail = (Snode<T>*) trail;
   T item;
   if(!IsEmpty() && temp_trail->link == temp) {
       if(p == ptr) return Pop();
       else {
	      item = temp->item;
	      temp_trail->link = temp->link;
	      delete temp;
	      size--;
       }
   } else {
       cerr << "Error : Cancellation in an empty single linked list" << endl;
       exit(-1);
   }
   return item;
}

template <class T>
slist_node Slist<T>::Search(const T &item) const
{
   for(Snode<T> *temp = ptr; temp && temp->item != item; temp = temp->link);
   return temp;
}

template <class T>
slist_node Slist<T>::Search(slist_node start, const T &item) const
{
   for(Snode<T> *temp = (Snode<T>*) start; temp && temp->item != item;
       temp = temp->link);
   return temp;
}

template <class T>
slist_node Slist<T>::SearchTrail(const T &item) const
{
   for(Snode<T> *temp = ptr; temp && temp->link && temp->link->item != item;
       temp = temp->link);
   if(temp && temp->link)  return temp;
   else return 0;
}

template <class T>
slist_node Slist<T>::SearchTrail(slist_node start, const T &item) const
{
   for(Snode<T> *temp = (Snode<T>*) start;
       temp && temp->link && temp->item != item;
       temp = temp->link);
   if(temp && temp->link)  return temp;
   else return 0;
}