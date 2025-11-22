#ifndef _LIST_H
#define _LIST_H

#include <iostream.h>
#include <stdlib.h>
#include <assert.h>

static const int NIL = 0;

typedef void *list_node;

template <class T>
class Node {
protected:
	     friend class List <T>;
	     friend ostream& operator << (ostream& os, List<T> &l);

	     T item;
	     Node *next;
	     Node *prec;
	     Node(T init_item, Node *init_next = 0, Node *init_prec = 0) :
		  item(init_item), next(init_next), prec(init_prec)
	     {   }
};

template <class T>
class List {
public:
	     List(void) : ptr(0), ptr_to_end(0), size(0) {  }
	     List(const List<T> &l);
	     List(T x);
	     ~List(void) { DeleteAll(); }
	     friend ostream& operator << (ostream& os, List<T> &l);
	     List& operator << (T item);
	     List& operator >> (T item);
	     List<T>& operator = (List<T> &l);
	     List<T>& operator += (List<T> &l);
	     int IsEmpty(void) const { return ptr == 0; }
	     List<T>& Push(T item);
	     List<T>& Append(T item);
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
	     List<T>& InsertRight(list_node p, T item);
	     List<T>& InsertLeft(list_node p, T item);
	     T Delete(list_node p);
	     list_node Search(T item) const;
	     list_node Search(list_node start, T item) const;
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
	     Queue<T>& Enqueue(T item) { Append(item); return *this; }
	     T Dequeue(void) { return Pop(); }
};



template <class T>
List<T>::List(const List<T> &l) : ptr(0), ptr_to_end(0), size(0)
{
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
}

template <class T>
List<T>::List(T x) : size(1), ptr(new Node<T>(x))
{
   assert(ptr);
   ptr_to_end = ptr;
}

template <class T>
ostream& operator << (ostream& os, List<T> &l)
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
List<T>& List<T>::operator = (List<T> &l)
{
   if(ptr == l.ptr) return *this;
   DeleteAll();
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
   return *this;
}

template <class T>
List<T>& List<T>::operator += (List<T> &l)
{
   for(Node<T> *temp = l.ptr; temp; temp = temp->next)
      Append(temp->item);
   return *this;
}

template <class T>
List<T>& List<T>::operator << (T item)
{
   return Append(item);
}

template <class T>
List<T>& List<T>::operator >> (T item)
{
   return Push(item);
}

template <class T>
List<T>& List<T>::Push(T item)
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
List<T>& List<T>::Append(T item)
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
   if(!IsEmpty()) {
      Node<T> *temp = ptr;
      T item = temp->item;

      ptr = ptr->next;
      if(ptr) ptr->prec = 0;
      else ptr_to_end = 0;
      delete temp;
      size--;
      return item;
   } else return NIL;
}

template <class T>
T List<T>::PopEnd(void)
{
   if(!IsEmpty()) {
      Node<T> *temp = ptr_to_end;
      T item = temp->item;

      ptr_to_end = ptr_to_end->prec;
      if(ptr_to_end) ptr_to_end->next = 0;
      else ptr = 0;
      delete temp;
      size--;
      return item;
   } else return NIL;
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
List<T>& List<T>::InsertRight(list_node p, T item)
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
List<T>& List<T>::InsertLeft(list_node p, T item)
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
   if(!IsEmpty()) {
     if(p == ptr) return Pop();
     else if(p == ptr_to_end) return PopEnd();
     else {
	  Node<T> *temp = (Node<T>*) p;
	  T item = temp->item;
	  temp->next->prec = temp->prec;
	  temp->prec->next = temp->next;
	  delete temp;
	  return item;
     }
   }
   return NIL;
}

template <class T>
list_node List<T>::Search(T item) const
{
   for(Node<T> *temp = ptr; temp && temp->item != item; temp = temp->next);
   return temp;
}

template <class T>
list_node List<T>::Search(list_node start, T item) const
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

#endif