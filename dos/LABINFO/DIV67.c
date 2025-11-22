# include <stdio.h>

main()
{
   int i;
   int ctrl;

   ctrl = 0;
   for(i=0; i<=1000; i++) 
      if((i%6 == 0) && (i%7 == 0)) {
         ctrl ++;
	 printf("%-6d", i);
	 if(ctrl == 10) {
	    printf("\n");
	    ctrl = 0;      
	 }
      }
} 