/*
	triang.cpp ver 1.0
	copyright (c) 1994 by 3G E. Medi S.Giorgio (NA)
*/

#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<conio.h>

float perimetro (int, int, float);
float area (int, int);

void main()
{
	int cat1,cat2;
	float ipo;
	float per,sup;
	char buffer[20];

	clrscr ();
	printf ("triang.cpp ver 1.0\n");
	printf ("Calcolo area e perimetro dei triangoli\n\n");

	printf ("\nINSERIRE IL VALORE DI CAT1\a: ");
	cat1 = atoi (gets(buffer));

	printf ("\nINSERIRE IL VALORE DI CAT2\a: ");
	cat2 = atoi (gets(buffer));

	ipo = sqrt((cat1*cat1)+(cat2*cat2));
	per = perimetro(cat1,cat2,ipo);
	sup = area(cat1,cat2);

	printf ("\nIL PERIMETRO Š %f,  L'AREA Š %f\n\a", per, sup);
	getchar ();

} /* end main */

/*
	perimetro (a, b, i)
	a, b = cateti
	i = ipotenusa
*/

float perimetro(int a,int b,float i)
{
	float p;

	p=a+b+i;

	return(p);
}

/*
	area (d, w)
	d, w = cateti
*/

float area(int d,int w)
{
	float s;

	s = (d*w)/2;

	return(s);
}