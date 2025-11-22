


# include <stdio.h>
# include "genlib.h"
# include "simpio.h"

void wrt(void);
main ()
{
 printf("  Inserisci una frase: ");
 wrt();
 printf("\n\n");
}

void wrt(void){
     char c;
     if ((c=getchar())!='\n'){
	 wrt();
	 putchar(c);
     }
}