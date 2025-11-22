#include <iostream.h>
#include "sstring.h"
#include "prqueue.h"
#include "tree.h"
#include "hufftree.h"

void main(void)
{
   HuffTree a(10);
   cout << a[a.Root()];
}