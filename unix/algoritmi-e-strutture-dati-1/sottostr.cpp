#include <iostream.h>
#include <string.h>

int sottostringa(char *s);
int sottostringa2(char *s);
int IsVocal(char c);

void main(void)
{
   char *s = "qwrty";

   cout << "\n" << sottostringa(s) << "\n";
   sottostringa2(s);
   cout << "\n" << s << "\n";
}

int sottostringa(char *s)
{
   int i, j;
   int len = strlen(s);

   for(i=0; i<len && !IsVocal(s[i]); i++);
   for(j=len-1; j>=0 && !IsVocal(s[j]); j--);
   if(i <= j) return j - i + 1;
   else return -1;
}

int sottostringa2(char *s)
{
   int i, j, k, l;
   int len = strlen(s);
   char buffer[256];

   for(i=0; i<len && !IsVocal(s[i]); i++);
   for(j=len-1; j>=0 && !IsVocal(s[j]); j--);
   if(i <= j) {
      for(k=0; k<i; k++) buffer[k] = s[k];
      for(l=j+1; l<=len; l++) buffer[k++] = s[l];
      strcpy(s, buffer);
      return j - i + 1;
   }
   else return -1;
}

int IsVocal(char c)
{
   return(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
	  c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
}
