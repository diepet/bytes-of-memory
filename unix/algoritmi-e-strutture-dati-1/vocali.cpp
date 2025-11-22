#include <iostream.h>
#include <string.h>

void conta_vocali(char *s);

void main(void)
{
   conta_vocali("forza napoli !");
}

void conta_vocali(char *s)
{
   int len = strlen(s);
   int j;
   int a, e, i, o, u;

   a = e = i = o = u = 0;
   for(j=0; j<len; j++) {
       switch(s[j]) {
	    case 'a' :
	    case 'A' : a++;
		       break;
	    case 'e' :
	    case 'E' : e++;
		       break;
	    case 'i' :
	    case 'I' : i++;
		       break;
	    case 'o' :
	    case 'O' : o++;
		       break;
	    case 'u' :
	    case 'U' : u++;
       }
   }
   cout << "\na: " << a;
   cout << "\ne: " << e;
   cout << "\ni: " << i;
   cout << "\no: " << o;
   cout << "\nu: " << u << "\n";
}