#include<stdio.h>
#include<stdlib.h>
#include<conio.h>

#define MAX 12

void push (int);
void pop (int *);
void display ();

int indice;			 /* Indice all'interno dello stack */
int vett [MAX];			 /* Vettore contente lo stack */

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
     printf("Programma di simulazione dello stack \n\n");
     printf("1. Inserimento di un valore sullo stack \n");
     printf("2. Prelievo di un valore dello stack \n");
     printf("3. Visualizzazione dello stack \n");
     printf("4. Fine della procedura \n");

     opz = getch ();

     switch (opz)
       {
	  case '1': printf("\nValore da inserire: ");
		    x = atoi (gets (buffer));
		    push (x); 	 /* Inserisci sullo stack */
		    break;
	  case '2': pop (&x);    /* Preleva dallo stack */
		    printf ("\nIl valore prelevato Š %d ",x);
		    getchar();
		    break;
	  case '3': display ();  /* Visualizza lo stack */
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
	     indice--;
	     vett [indice] = v;
	   }
	else
	   {
	     printf("\n\nLo stack Š pieno!\a");
	     getchar();
	   }
}  /* end of push */

void pop (int *v)
{
	if (indice < MAX)
	   {
	      *v = vett [indice];
	      indice++;
	   }
} /* end of pop */

void display ()
{
	int i;

	printf("\n\nStato dello stack \n");
	printf("Indice = %d \n",indice);
	printf("Contenuto: ");
	for (i = MAX-1;i >= indice;i--) printf(" %d ",vett[i]);

	if (indice == MAX) printf("\n\nLo stack Š vuoto!");

	if(indice == 0) printf("\n\nLo stack Š pieno!\a");

	getchar ();

} /* end of display */