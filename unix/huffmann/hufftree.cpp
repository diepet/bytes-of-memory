#include "tree.h"
#include "hufftree.h"

HuffTree& HuffTree::operator = (const HuffTree &x)
{
   if(root == x.root) return *this;
   EraseTree();
   root = Copy(x.root);
   return *this;
}

int HuffTree::operator < (const HuffTree &x) const
{
   HuffNode a, b;
   if(IsEmpty()) a.Frequence(-1);
   else a = (*this)[root];
   if(x.IsEmpty()) b.Frequence(-1);
   else b = x[x.root];
   return a < b;
}

int HuffTree::operator == (const HuffTree &x) const
{
   HuffNode a, b;
   if(IsEmpty()) a.Frequence(-1);
   else a = (*this)[root];
   if(x.IsEmpty()) b.Frequence(-1);
   else b = x[x.root];
   return a == b;
}

int HuffTree::operator > (const HuffTree &x) const
{
   HuffNode a, b;
   if(IsEmpty()) a.Frequence(-1);
   else a = (*this)[root];
   if(x.IsEmpty()) b.Frequence(-1);
   else b = x[x.root];
   return a > b;
}