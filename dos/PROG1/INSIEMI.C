/* 5.10 Rappresentazione degli insiemi */

#include <stdio.h>

#define MAX_ELEMENTI 12

int padre[MAX_ELEMENTI];
int conta[MAX_ELEMENTI];

void init(void);

void unione1(int i, int j);
int trova(int i);
void unione2(int i, int j);

void main()
{
   int i;
   init();
   unione2(0,1);
   unione2(2,3);
   unione2(4,5);
   unione2(6,7);
   unione2(0,2);
   unione2(4,6);
   unione2(0,4);
   for(i=0; i<10; i++)  printf("\n [%d] %d", i, padre[i]);

   init();
   unione2(trova(0), trova(4));
   unione2(trova(3), trova(1));
   unione2(trova(6), trova(10));
   unione2(trova(8), trova(9));
   unione2(trova(7), trova(4));
   unione2(trova(6), trova(8));
   unione2(trova(3), trova(5));
   unione2(trova(2), trova(11));
   unione2(trova(11), trova(0));
   printf("\n");
   for(i=0; i<12; i++)  printf("\n [%d] %d", i, padre[i]);

   getchar();
}

void init(void)
{
/* inizializza vettore padre */
   int i;
   for(i=0; i<MAX_ELEMENTI; i++)
	padre[i] = -1;
}

int trova(int i)
{
   for(; padre[i] >= 0; i = padre[i])
     ;
   return(i);
}
void unione1(int i, int j)
{
   padre[i] = j;
}

void unione2(int i, int j)
{
/* unione degli insiemi con radici i e j, i != j, mediante
   il criterio di unione pesata; padre[i] = -conta[i] e
   padre[j] = -conta[j]; */
   int temp = padre[i] + padre[j];
   if(padre[i] > padre[j]) {
     padre[i] = j;
     padre[j] = temp;
   }
   else {
     padre[j] = i;
     padre[i] = temp;
   }
}