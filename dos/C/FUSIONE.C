/*
  FUSIONE.CPP ver 1.0
  Questo programma svolge la fusione di due vettori ordinati.
*/

#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

# define N1 20         /*dimensione primo vettore */
# define N2 20         /*dimensione secomdo vettore */
main()
{
    int a[N1], b[N2], c[N1+N2];
    int i, j, k;
    int swap;

 clrscr();

    for (i=0; i<N1; i++) a[i]=rand()%1000+1000;
    for (i=0; i<N2; i++) b[i]=rand()%1000+1000;

    for (i=0; i<N1-1; i++)
	for (j=i+1; j<N1; j++)
	    if (a[i] > a[j])
	       {
		swap=a[i];
		a[i]=a[j];
		a[j]=swap;
	       }

     printf(" Il primo vettore ordinato Š:\n");
     for (i=0; i<N1; i++) printf("%8d",a[i]);

     getchar ();

     for (i=0; i<N2-1; i++)
	 for (j=i+1; j<N2; j++)
	     if (b[i]>b[j])
		{
		 swap=b[i];
		 b[i]=b[j];
		 b[j]=swap;
		}

     printf(" \nIL secondo vettore ordinato,Š:\n");
     for (i=0; i<N2; i++) printf("%8d",b[i]);

     getchar ();

     i=0;
     j=0;
     k=0;
     do
      {
       if (a[i] < b[j])
	  {
	   c[k]=a[i];
	   i++;
	   k++;
	  }
	  else
	     {
	      c[k]=b[j];
	      j++;
	      k++;
	     }
      }
     while ((i<N1)||(j<N2));

     if (i==N1)
	{
	do
	 {
	  c[k]=b[j];
	  k++;
	  j++;
	 }
	while (j==N2);
	}
	else
	   do
	    {
	     c[k]=a[i];
	     k++;
	     i++;
	    }
	   while(i==N1);

     printf(" Il vettore di fusione dei precedenti,Š:\n");
     for (i=0; i<N1+N2; i++) printf("%8d",c[i]);

getchar();
}