#include <iostream.h>
#include <stdlib.h>
#include <assert.h>

typedef void *list_node;

template <class T>
class Node {
protected:
	     friend class List <T>;
	     friend ostream& operator << (ostream& os, const List<T> &l);

	     T item;
	     Node *next;
	     Node *prec;
	     Node(const T &init_item, Node *init_next = 0,
		  Node *init_prec = 0) :
		  item(init_item), next(init_next), prec(init_prec)
	     {   }
};

template <class T>
class List {
public:
	     List(void) : ptr(0), ptr_to_end(0), size(0) {  }
	     List(const List<T> &l);
	     List(const T &x);
	     ~List(void) { DeleteAll(); }
	     friend ostream& operator << (ostream& os, const List<T> &l);
	     List<T>& operator = (const List<T> &l);
	     List<T>& operator += (const List<T> &l);
	     int operator == (const List<T> &l) const;
	     int operator != (const List<T> &l) const;
	     int IsEmpty(void) const { return ptr == 0; }
	     List<T>& operator << (const T &item);
	     List<T>& operator >> (const T &item);
	     List<T>& Push(const T &item);
	     List<T>& Append(const T &item);
	     T Pop(void);
	     T PopEnd(void);
	     List<T>& DeleteAll(void);
	     int Length(void) const { return size; }
	     list_node First(void) const { return ptr; }
	     list_node Last(void) const { return ptr_to_end; }
	     T Contents(list_node p) const;
	     T& operator [] (list_node p);
	     T operator [] (list_node p) const;
	     list_node Succ(list_node p) const;
	     list_node Prec(list_node p) const;
	     List<T>& InsertRight(list_node p, const T &item);
	     List<T>& InsertLeft(list_node p, const T &item);
	     T Delete(list_node p);
	     list_node Search(const T &item) const;
	     list_node Search(list_node start, const T &item) const;
	     List<T>& Sort(void);
protected:
	     Node<T> *ptr;
	     Node<T> *ptr_to_end;
	     int size;
};

template <class T>
class Queue : private List<T> {
public:
	     Queue(void) : List<T>() { }
	     Queue(const Queue<T> &x) : List<T>(x) { }
	     Queue(T x) : List<T>(x) { }
	     int IsEmpty(void) const { return List<T>::IsEmpty(); }
	     int Length(void) const { return List<T>::Length(); }
	     Queue<T>& Enqueue(const T &item) { Append(item); return *this; }
	     T Dequeue(void) { return Pop(); }
};

void main(void)
{
   List<char> x, y;
   x << 'x' << 's' << 'a' << 'd';
   y << '6' << '3' << '1' << '2';
   x += y;
   y = x; List<char> z;
   cout << (x == y) << endl;
   cout << "La lista contiene : " << x << x.Length() << endl;
}

template <class T>
List<T>::List(const List<T> &l) : ptr(0), ptr_to_end(0), size(0)
{
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
}

template <class T>
List<T>::List(const T &x) : size(1), ptr(new Node<T>(x))
{
   assert(ptr);
   ptr_to_end = ptr;
}

template <class T>
ostream& operator << (ostream& os, const List<T> &l)
{
   Node<T> *temp = l.ptr;

   os << '<';
   while(temp) {
      os << " " << temp->item;
      temp = temp->next;
   }
   os << " >";
   return os;
}

template <class T>
List<T>& List<T>::operator = (const List<T> &l)
{
   if(ptr == l.ptr) return *this;
   DeleteAll();
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
   return *this;
}

template <class T>
List<T>& List<T>::operator += (const List<T> &l)
{
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
   return *this;
}

template <class T>
int List<T>::operator == (const List<T> &l) const
{
   if(!ptr && !l.ptr) return 1;
   else if(size == l.size) {
       Node<T> *a = ptr, *b = l.ptr;
       while(a && a->item == b->item) {
	    a = a->next;
	    b = b->next;
       }
       return a == 0;
   } else return 0;
}

template <class T>
int List<T>::operator != (const List<T> &l) const
{
   if(!ptr && !l.ptr) return 0;
   else if(size == l.size) {
       Node<T> *a = ptr, *b = l.ptr;
       while(a && a->item == b->item) {
	    a = a->next;
	    b = b->next;
       }
       return a != 0;
   } else return 1;
}

template <class T>
List<T>& List<T>::operator << (const T &item)
{
   return Append(item);
}

template <class T>
List<T>& List<T>::operator >> (const T &item)
{
   return Push(item);
}

template <class T>
List<T>& List<T>::Push(const T &item)
{
   Node<T> *node = new Node<T>(item, ptr);
   assert(node != 0);

   if(IsEmpty()) ptr_to_end = node;
   else  ptr->prec = node;
   ptr = node;
   size++;
   return *this;
}

template <class T>
List<T>& List<T>::Append(const T &item)
{
   Node<T> *node = new Node<T>(item, 0, ptr_to_end);
   assert(node != 0);

   if(!IsEmpty())
       ptr_to_end->next = node;
   else
       ptr = node;
   ptr_to_end = node;
   size++;
   return *this;
}

template <class T>
T List<T>::Pop(void)
{
   T item;
   if(!IsEmpty()) {
      Node<T> *temp = ptr;
      item = temp->item;

      ptr = ptr->next;
      if(ptr) ptr->prec = 0;
      else ptr_to_end = 0;
      delete temp;
      size--;
   } else {
      cerr << "Error : Extraction in an empty list" << endl;
      exit(-1);
   }
   return item;
}

template <class T>
T List<T>::PopEnd(void)
{
   T item;
   if(!IsEmpty()) {
      Node<T> *temp = ptr_to_end;
      item = temp->item;

      ptr_to_end = ptr_to_end->prec;
      if(ptr_to_end) ptr_to_end->next = 0;
      else ptr = 0;
      delete temp;
      size--;
   } else {
      cerr << "Error : Extraction in an empty list" << endl;
      exit(-1);
   }
   return item;
}

template <class T>
List<T>& List<T>::DeleteAll(void)
{
   Node<T> *temp;
   while(ptr) {
     temp = ptr;
     ptr = ptr->next;
     delete temp;
   }
   ptr_to_end = 0;
   size = 0;
   return *this;
}

template <class T>
inline T List<T>::Contents(list_node p) const
{
   assert(p);
   return * (T*) p;
}

template <class T>
inline T& List<T>::operator [] (list_node p)
{
   assert(p);
   return * (T*) p;
}

template <class T>
T List<T>::operator [] (list_node p) const
{
   assert(p);
   return * (T*) p;
}

template <class T>
inline list_node List<T>::Succ(list_node p) const
{
   if(p) return ((Node<T>*) p)->next;
   else return 0;
}

template <class T>
inline list_node List<T>::Prec(list_node p) const
{
   if(p) return ((Node<T>*) p)->prec;
   else return 0;
}

template <class T>
List<T>& List<T>::InsertRight(list_node p, const T &item)
{
   assert(p);
   Node<T> *pn = (Node<T>*) p;
   Node<T> *node = new Node<T>(item, pn->next, pn);
   assert(node);
   if(pn == ptr_to_end) ptr_to_end = node;
   else pn->next->prec = node;
   pn->next = node;
   size++;
   return *this;
}

template <class T>
List<T>& List<T>::InsertLeft(list_node p, const T &item)
{
   assert(p);
   Node<T> *pn = (Node<T>*) p;
   Node<T> *node = new Node<T>(item, pn, pn->prec);
   assert(node);
   if(pn == ptr) ptr = node;
   else pn->prec->next = node;
   pn->prec = node;
   size++;
   return *this;
}

template <class T>
T List<T>::Delete(list_node p)
{
   assert(p);
   T item;
   if(!IsEmpty()) {
     Node<T> *temp = (Node<T>*) p;
     item = temp->item;
     if(p == ptr) return Pop();
     else if(p == ptr_to_end) return PopEnd();
     else {
	  temp->next->prec = temp->prec;
	  temp->prec->next = temp->next;
	  delete temp;
	  size--;
     }
   } else {
      cerr << "Error : Cancellation in an empty list" << endl;
      exit(-1);
   }
   return item;
}

template <class T>
list_node List<T>::Search(const T &item) const
{
   for(Node<T> *temp = ptr; temp && temp->item != item; temp = temp->next);
   return temp;
}

template <class T>
list_node List<T>::Search(list_node start, const T &item) const
{
   for(Node<T> *temp = (Node<T>*) start; temp && temp->item != item;
       temp = temp->next);
   return temp;
}

template <class T>
List<T>& List<T>::Sort(void)
{
   /*
   if(!IsEmpty()) {
     Node<T> *i = ptr->next, *j;
     T temp;

     while(i) {
	temp = i->item;
	for(j = i->prec; j && temp < j->item; j = j->prec)
	     j->next->item = j->item;
	j->next->item = temp;
	i = i->next;
     }
   }
   */
   return *this;
}