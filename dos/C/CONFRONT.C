#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

main()
{
 clrscr();
 int i,j;
 int n;
 char string[40],word[10];

 printf ("Inserisci una frase:");
 gets (string);
 printf ("\nInserisci una parola:");
 gets (word);

 n = 0;

 for (i=0; i<strlen(word); i++)
  {
   for(j=i; j<strlen(string); j++)
    {
     if (word[i+n] == string[j])
      {
       n ++;
       if (n == strlen(word) && string[j+1] == ' ' || 13)
	{
	 printf ("\nLa parola Š contenuta nella frase");
	 getch ();
	 exit (0);
	}
      }
      else
       n = 0;
    }
  }
 printf ("\nLa parola non Š contenuta nella frase");
 getch ();
}