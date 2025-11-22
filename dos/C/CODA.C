#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define MAX 12

void push (int);
void pop (int *);
void display ();

int indice;			 /* Indice all'interno della coda */
int vett [MAX];			 /* Vettore contente la coda */

main()
{
     char opz;			 /* Scelta dell'utente */
     int x;			 /* Variabile generica */
     char buffer[20];		 /* Buffer di input */

     indice = MAX;
     while (1)
     {
     clrscr();
     printf("IV G - 1994/95 - Gruppo 5 \n");
     printf("Programma di simulazione della coda \n\n");
     printf("1. Inserimento di un valore sulla coda \n");
     printf("2. Prelievo di un valore della coda \n");
     printf("3. Visualizzazione della coda \n");
     printf("4. Fine della procedura \n");

     opz = getch ();

     switch (opz)
       {
	  case '1': printf("\nValore da inserire: ");
		    x = atoi (gets (buffer));
		    push (x); 	 /* Inserisci sulla coda */
		    break;
	  case '2': pop (&x);    /* Preleva dalla coda */
		    printf ("\nIl valore prelevato Š %d ",x);
		    getchar();
		    break;
	  case '3': display ();  /* Visualizza la coda */
		    break;
	  case '4': exit (0);    /* Fine del programma */
		    break;
       }  /* end of switch */

     }
} /* end main */

void push (int v)
{
	if (indice)
	   {
	     indice --;
	     vett [indice] = v;
	   }
	else
	   {
	     printf("\n\nLa coda Š piena!\a");
	     getchar();
	   }
}  /* end of push */

void pop (int *v)
{
	int i;
	if (indice < MAX)
	   {
	      *v = vett [MAX-1];
	      for(i=MAX-1; i>indice; i--)   vett[i] = vett[i-1];
	      indice ++;

	   }
} /* end of pop */

void display ()
{
	int i;

	printf("\n\nStato della coda \n");
	printf("Indice = %d \n",indice);
	printf("Contenuto: ");
	for (i = MAX-1;i >= indice;i--) printf(" %d ",vett[i]);

	if (indice == MAX) printf("\n\nLa coda Š vuota!");

	if(indice == 0) printf("\n\nLa coda Š piena!\a");

	getchar ();

} /* end of display */