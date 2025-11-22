/*
  PARITA.CPP ver 1.0
  Questo programma ci codifica un carattere in binario(tramite la funzione
  printb),conta i bit a 1,e fornisce il bit di parita.
*/
#include<stdio.h>
#include<string.h>
#include<math.h>
#include<conio.h>

#define m 100

void printb (unsigned char);

main()

{
    int a,b,c,trasm,totale;
    char vett[m];

    clrscr ();
    printf ("Inserire il messaggio: ");
    gets (vett);
    printf ("\n");

    totale = 0;
    for (a=0; vett[a] != '\0'; a++)    /* per una stringa la fine del */
	{                              /* messaggio Š indicata con \0 */
	 printf ("%c ", vett[a]);
	 printb (vett[a]);

	 trasm = 0;                    /* & rappresenta la filtrazione */
				       /*tra una porta and di vett[a] e c */
	 for (b=0; b<8; b++)
	     {
	       c = pow (2, b);         /* 2 elevato al valore b */
	       if (vett[a] & c) { trasm++; totale++; }
	     }

	 printf ("   Numero bit a 1 = %d", trasm);

	 printf ("   Bit di parit… = ");
	 if (trasm % 2) printf ("1\n"); else printf ("0\n");
	 }

    printf ("\n             Numero totale di bit a 1 = %d\n", totale);
    getchar ();

} /* end main */

/*
	funzione "printb" per la stampa del valore binario di
	un valore di tipo byte
*/

void printb (unsigned char ch)
{
	short int i;
	unsigned char mask;

	mask = 0x80;        /* configurazione di 80 in binario con un byte */
	for (i=0; i<8; i++)
	    {
	     if (ch & mask) printf ("1"); else printf ("0");
	     mask = mask >> 1;       /* >> shift verso destra del valore */
				     /* binario in  mask */
	    }

} /* end printb */