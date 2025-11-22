#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

main(int argc,char *argv[])
 {
  int i;

  if (argc==1)
   printf("Non ci sono parametri\n");
  else
   {
    printf("Ci sono %d parametri \n",argc-1);
    printf("I parametri sono:\n");
    for(i=1;i<argc;i++)
     printf("%s\n",argv[i]);
   }
   return(0);
  }


