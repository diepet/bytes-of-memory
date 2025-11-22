#ifndef _TREE_H
#define _TREE_H

#include <assert.h>

typedef void *tree_node;

template <class T>
class Tnode {
protected:
	     friend class Tree<T>;

	     T item;
	     Tnode *left;
	     Tnode *right;
	     Tnode *parent;
	     Tnode(const T &init_item, Tnode *init_left = 0,
		   Tnode *init_right = 0,
		   Tnode *init_parent = 0) : item(init_item), left(init_left),
					     right(init_right),
					     parent(init_parent)
	     {   }
};


template <class T>
class Tree {
public:
	     Tree(void) : root(0) { }
	     Tree(const T &item);
	     Tree(const Tree<T>&);
	     ~Tree(void);
	     Tree<T>& operator = (const Tree<T> &);
	     T& operator [] (tree_node n);
	     T operator [] (tree_node n) const;
	     tree_node Root(void) const { return root; }
	     tree_node Left(tree_node n) const;
	     tree_node Right(tree_node n) const;
	     int Size(void) const { return Size(root); }
	     int Size(tree_node start) const;
	     int IsEmpty(void) const { return IsEmpty(root); }
	     int IsEmpty(tree_node start) const { return !start; }
	     int IsLead(tree_node n) const;
	     int Grade(tree_node n) const;
	     Tree<T>& InitInsert(const T &item);
	     Tree<T>& InsertLeft(tree_node n, const T &item);
	     Tree<T>& InsertLeft(tree_node n, const Tree<T> &x);
	     Tree<T>& InsertLeft(tree_node n, tree_node child);
	     Tree<T>& InsertRight(tree_node n, const T &item);
	     Tree<T>& InsertRight(tree_node n, const Tree<T> &x);
	     Tree<T>& InsertRight(tree_node n, tree_node child);
	     Tree<T>& EraseTree(void) { return EraseTree(root); }
	     Tree<T>& EraseTree(tree_node start);
	     Tree<T>& Remove(tree_node n);
	     tree_node Search(const T &item) const { return Search(item, root); }
	     tree_node Search(const T &item, tree_node start) const;
	     T* Preorder(int &n) const { return Preorder(root, n); }
	     T* Preorder(tree_node start, int &n) const;
	     T* Inorder(int &n) const { return Inorder(root, n); }
	     T* Inorder(tree_node start, int &n) const;
	     T* Postorder(int &n) const { return Postorder(root, n); }
	     T* Postorder(tree_node start, int &n) const;
protected:
	     Tnode<T> *root;

	     Tnode<T>* Copy(Tnode<T> *);
	     Tnode<T>* CopyRest(Tnode<T> *p, Tnode<T> *start);
	     void PreorderVisit(Tnode<T> *start, T *arr, int &i) const;
	     void InorderVisit(Tnode<T> *start, T *arr, int &i) const;
	     void PostorderVisit(Tnode<T> *start, T *arr, int &i) const;
};




template <class T>
Tree<T>::Tree(const T &item) : root(new Tnode<T>(item))
{
   assert(root);
}

template <class T>
Tree<T>::Tree(const Tree<T> &x) : root(0)
{
   if(!IsEmpty(x.root))
      root = Copy(x.root);
}

template <class T>
Tree<T>::~Tree(void)
{
   EraseTree();
}

template <class T>
Tree<T>& Tree<T>::operator = (const Tree<T> &x)
{
   if(root == x.root) return *this;
   EraseTree();
   root = Copy(x.root);
   return *this;
}

template <class T>
T& Tree<T>::operator [] (tree_node n)
{
   assert(n);
   return ((Tnode<T> *) n)->item;
}

template <class T>
T Tree<T>::operator [] (tree_node n) const
{
   assert(n);
   return ((Tnode<T> *) n)->item;
}

template <class T>
tree_node Tree<T>::Left(tree_node n) const
{
   assert(n);
   return ((Tnode<T> *) n)->left;
}

template <class T>
tree_node Tree<T>::Right(tree_node n) const
{
   assert(n);
   return ((Tnode<T> *) n)->right;
}

template <class T>
int Tree<T>::Size(tree_node start) const
{
   if(start == 0) return 0;
   int l = Size(((Tnode <T> *) start)->left);
   int r = Size(((Tnode <T> *) start)->right);
   return l + r + 1;
}

template <class T>
inline int Tree<T>::IsLead(tree_node n) const
{
   return n && !((Tnode <T> *) n)->left && !((Tnode <T> *) n)->right;
}

template <class T>
int Tree<T>::Grade(tree_node n) const
{
   Tnode<T> *temp = (Tnode<T> *) n;
   if(!temp) return -1;
   int g = 0;
   if(temp->left) g++;
   if(temp->right) g++;
   return g;
}

template <class T>
Tree<T>& Tree<T>::InitInsert(const T &item)
{
   if(!IsEmpty()) EraseTree();
   root = new Tnode<T> (item);
   assert(root);
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertLeft(tree_node n, const T &item)
{
   if(IsEmpty()) InitInsert(item);
   else {
      assert(n);
      Tnode<T> *node = (Tnode<T> *) n;
      Tnode<T> *temp = new Tnode<T> (item, node->left, 0, node);
      assert(temp);
      if(node->left) node->left->parent = temp;
      node->left = temp;
   }
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertLeft(tree_node n, const Tree<T> &x)
{
   if(IsEmpty()) *this = x;
   else {
      assert(n);
      Tree *temp = new Tree(x);
      assert(temp);
      Tnode<T> *node = (Tnode<T> *) n;
      EraseTree(node->left);
      temp->root->parent = node;
      node->left = temp->root;
   }
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertLeft(tree_node n, tree_node child)
{
   if(!IsEmpty()) {
      assert(n && child);
      ((Tnode<T> *) n)->left = (Tnode<T> *) child;
      ((Tnode<T> *) child)->parent = (Tnode<T> *) n;
   }
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertRight(tree_node n, const T &item)
{
   if(IsEmpty()) InitInsert(item);
   else {
      assert(n);
      Tnode<T> *node = (Tnode<T> *) n;
      Tnode<T> *temp = new Tnode<T> (item, 0, node->right, node);
      assert(temp);
      if(node->right) node->right->parent = temp;
      node->right = temp;
   }
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertRight(tree_node n, const Tree<T> &x)
{
   if(IsEmpty()) *this = x;
   else {
      assert(n);
      Tree *temp = new Tree(x);
      assert(temp);
      Tnode<T> *node = (Tnode<T> *) n;
      EraseTree(node->right);
      temp->root->parent = node;
      node->right = temp->root;
   }
   return *this;
}

template <class T>
Tree<T>& Tree<T>::InsertRight(tree_node n, tree_node child)
{
   if(!IsEmpty()) {
      assert(n && child);
      ((Tnode<T> *) n)->right = (Tnode<T> *) child;
      ((Tnode<T> *) child)->parent = (Tnode<T> *) n;
   }
   return *this;
}


template <class T>
Tree<T>& Tree<T>::EraseTree(tree_node start)
{
   if(IsEmpty(start)) return *this;
   Tnode<T> *node_start = (Tnode<T> *) start;
   EraseTree(node_start->left);
   EraseTree(node_start->right);
   if(node_start->parent)
      if(node_start->parent->left == node_start)
	   node_start->parent->left = 0;
      else
	   node_start->parent->right = 0;
   if(node_start == root) root = 0;
   delete node_start;
   return *this;
}

template <class T>
Tree<T>& Tree<T>::Remove(tree_node n)
{
   int g = Grade(n);

   if(g == 0 || g == 1) {
      Tnode<T> *child;
      Tnode<T> *temp = (Tnode<T> *) n;
      Tnode<T> *p = temp->parent;
      if(g == 1) {
	 if(temp->left) child = temp->left;
	 else child = temp->right;
	 child->parent = p;
      } else child = 0;

      if(p) {
	 if(p->left == temp) p->left = child;
	 else p->right = child;
      } else root = child;

      delete temp;
   }

   return *this;
}

template <class T>
tree_node Tree<T>::Search(const T &item, tree_node start) const
{
   if(IsEmpty(start)) return 0;
   if(((Tnode<T> *) start)->item == item) return start;
   tree_node search_left = Search(item, ((Tnode<T> *) start)->left);
   tree_node search_right = Search(item, ((Tnode<T> *) start)->right);
   if(search_left) return(search_left);
   else if(search_right) return(search_right);
   else return 0;
}

template <class T>
T* Tree<T>::Preorder(tree_node start, int &n) const
{
   n = 0;
   if(start == 0) return 0;

   n = Size(start);
   T *arr = new T[n];
   assert(arr);
   int i = 0;
   PreorderVisit(((Tnode<T> *) start), arr, i);
   return arr;
}

template <class T>
T* Tree<T>::Inorder(tree_node start, int &n) const
{
   n = 0;
   if(start == 0) return 0;

   n = Size(start);
   T *arr = new T[n];
   assert(arr);
   int i = 0;
   InorderVisit(((Tnode<T> *) start), arr, i);
   return arr;
}

template <class T>
T* Tree<T>::Postorder(tree_node start, int &n) const
{
   n = 0;
   if(start == 0) return 0;

   n = Size(start);
   T *arr = new T[n];
   assert(arr);
   int i = 0;
   PostorderVisit(((Tnode<T> *) start), arr, i);
   return arr;
}

template <class T>
Tnode<T>* Tree<T>::Copy(Tnode<T> *start)
{
   if(start == 0) return 0;
   Tnode<T> *temp = new Tnode<T>(start->item);
   assert(temp);
   temp->parent = 0;
   temp->left = CopyRest(temp, start->left);
   temp->right = CopyRest(temp, start->right);
   return temp;
}

template <class T>
Tnode<T>* Tree<T>::CopyRest(Tnode<T> *p, Tnode<T> *start)
{
   if(start == 0) return 0;
   Tnode<T> *temp = new Tnode<T>(start->item);
   assert(temp);
   temp->parent = p;
   temp->left = CopyRest(temp, start->left);
   temp->right = CopyRest(temp, start->right);
   return temp;
}

template <class T>
void Tree<T>::PreorderVisit(Tnode<T> *start, T *arr, int &i) const
{
   if(start) {
      arr[i++] = start->item;
      PreorderVisit(start->left, arr, i);
      PreorderVisit(start->right, arr, i);
   }
}

template <class T>
void Tree<T>::InorderVisit(Tnode<T> *start, T *arr, int &i) const
{
   if(start) {
      InorderVisit(start->left, arr, i);
      arr[i++] = start->item;
      InorderVisit(start->right, arr, i);
   }
}

template <class T>
void Tree<T>::PostorderVisit(Tnode<T> *start, T *arr, int &i) const
{
   if(start) {
      PostorderVisit(start->left, arr, i);
      PostorderVisit(start->right, arr, i);
      arr[i++] = start->item;
   }
}

#endif