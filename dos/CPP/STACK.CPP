#include <iostream.h>

enum bool { FALSE, TRUE };

class Stack {
	      int *ptr;
	      int top;
	      int dim;
public:
	      Stack(int dimension = 10);
	      ~Stack(void) { delete ptr; }
	      bool IsEmpty(void);
	      bool IsFull(void);
	      void Push(int item);
	      int Pop(void);
	      void Show(void);
};

void main(void)
{
   Stack x;
   x.Push(40);
   x.Push(20);
   x.Push(340);
   x.Push(20);
   x.Pop();
   x.Pop();
   x.Show();
}

Stack::Stack(int dimension)
{
   dim = dimension;
   top = -1;
   ptr = new int[dimension];
}

bool Stack::IsEmpty(void)
{
   return (top == -1) ? TRUE : FALSE;
}

bool Stack::IsFull(void)
{
   return (top == dim - 1) ? TRUE : FALSE;
}

void Stack::Push(int item)
{
   if(!IsFull())
      ptr[++top] = item;
}

int Stack::Pop(void)
{
   if(!IsEmpty())
      return ptr[top--];
}

void Stack::Show(void)
{
   int i;

   cout << "\nGli elementi dello stack sono : ";
   for(i=0; i<=top; i++)  cout << " " << ptr[i];
   cout << "\n";
}