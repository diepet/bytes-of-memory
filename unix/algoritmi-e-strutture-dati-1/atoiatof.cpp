#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <iostream.h>

int atoi(char *s);
double atof(char *s);

void main(void)
{
   char buf[100];

   cin >> buf;
   double x = atof(buf);
   cout << x;
}

int atoi(char *s)
{
   int len = strlen(s);
   int i;
   int val = 0;

   for(i=0; i<len; i++) {
       if(s[i] >= '0' && s[i] <= '9')
	   val += (s[i] - '0') * pow(10, len - i - 1);
       else {
	      cout << "\nErrore in atoi\n";
	      exit(1);
       }
   }
   return val;
}

double atof(char *s)
{
   int len = strlen(s);
   int lendec = 0;
   int i, j;
   double val = 0;

   for(i=0; i<len && s[i] != '.'; i++) lendec++;

   for(i=0; i<lendec; i++) {
       if(s[i] >= '0' && s[i] <= '9')
	   val += (s[i] - '0') * pow(10, lendec - i - 1);
       else {
	      cout << "\nErrore in atof\n";
	      exit(1);
       }
   }

   for(j=lendec+1; j<len; j++) {
       if(s[j] >= '0' && s[j] <= '9')
	   val += (s[j] - '0') * pow(10, lendec - j);
       else {
	      cout << "\nErrore in atof\n";
	      exit(1);
       }
   }
   return val;
}