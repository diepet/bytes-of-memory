#include<stdio.h>
#include<stdlib.h>
main()
{
 int i;
 srand(time(NULL));
 for(i=0;i<3;i++)
   printf("%d\n",rand()%90);
 getchar();
}