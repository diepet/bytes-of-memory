/* rappresentazione di numeri binari*/

#include<stdio.h>
#include<conio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>
main()
{
char bin[32],dec[11],s[2];
long int num,rest;
int i,j;
float numf;
numf=0;
i=0;
do
  {
   clrscr();
   printf("inserisci un numero intero da 0 a 2^(32-1):  ");
   gets(dec);
   numf=atof(dec);
   }while ((numf<0)||(numf>(pow(2,32)-1)));
num=numf;
do
  {rest=(num%2);
   num=num/2;
   if (rest==0)
   bin[i]='0';
   else bin[i]='1';
   i++;
   }while(num!=0);
printf("la rappresentazione binaria del numero ‚  ");
for (j=i-1;j>=0;j--){
    printf("%c",bin[j]);
}
gets(s);
}