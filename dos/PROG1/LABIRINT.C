/* 3.3 Un problema di labirinti */

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX_STACK_SIZE 100
#define RIGA_USCITA 10
#define COL_USCITA 10
#define FALSE 0
#define TRUE 1

typedef struct {
		 int orizz;
		 int vert;
	       } offset;
offset mossa[8];

typedef struct {
		 int riga;
		 int col;
		 int dir;
	       } elemento;
elemento stack[MAX_STACK_SIZE];
int top;

short int lab[12][12];
short int segna[12][12];

void path(void);
void add(int *top, elemento item);
elemento delet(int *top);

void main()
{
/* ESERCIZIO n.5 */
   int i, j;

   mossa[0].vert = -1;  mossa[0].orizz = 0; /* inizializza vettore mossa */
   mossa[1].vert = -1;  mossa[1].orizz = 1;
   mossa[2].vert =  0;  mossa[2].orizz = 1;
   mossa[3].vert =  1;  mossa[3].orizz = 1;
   mossa[4].vert =  1;  mossa[4].orizz = 0;
   mossa[5].vert =  1;  mossa[5].orizz = -1;
   mossa[6].vert =  0;  mossa[6].orizz = -1;
   mossa[7].vert = -1;  mossa[7].orizz = -1;

   for(i=0; i<12; i++)       /* inizializza lab e segna */
      for(j=0; j<12; j++) {
	  lab[i][j] = 1;
	  segna[i][j] = 0;
      }

   randomize();             /* genera un labirinto casuale */
   for(i=1; i<11; i++)
      for(j=1; j<11; j++)
	  lab[i][j] = rand() % 2;
   lab[1][1] = lab[RIGA_USCITA][COL_USCITA] = 0;

   clrscr();                /* stampa il labirinto in alto a destra */
   for(i=1; i<11; i++) {
      gotoxy(58, i);
      for(j=1; j<11; j++)
	  printf("%d ", lab[i][j]);
   }
   gotoxy(1, 1);

   path();
}

void path(void)
{
/* genera un percorso (path) attraverso il labirinto,
   se tale percorso esiste */
   int i, riga, col, riga_succ, col_succ, dir, trovato = FALSE;
   elemento posizione;

   segna[1][1] = 1;  top = 0;
   stack[0].riga = 1;  stack[0].col = 1;  stack[0].dir = 1;
   while(top > -1 && !trovato) {
       posizione = delet(&top);
       riga = posizione.riga;  col = posizione.col;
       dir = posizione.dir;
       while(dir < 8 && !trovato) {
	   riga_succ = riga + mossa[dir].vert;
	   col_succ = col + mossa[dir].orizz;
	   if(riga_succ == RIGA_USCITA && col_succ == COL_USCITA)
		   trovato = TRUE;
	   else if(!lab[riga_succ][col_succ] && !segna[riga_succ][col_succ]) {
		   segna[riga_succ][col_succ] = 1;
		   posizione.riga = riga;  posizione.col = col;
		   posizione.dir = ++dir;
		   add(&top, posizione);
		   riga = riga_succ;  col = col_succ;  dir = 0;
	   }
	   else ++dir;
       }
   }

   if(trovato) {
      printf("Il percorso Š:\n");
      printf("riga  col\n");
      for(i = 0; i <= top; i++)
	 printf("%2d%5d\n", stack[i].riga, stack[i].col);
      printf("%2d%5d\n", riga, col);
      printf("%2d%5d\n", RIGA_USCITA, COL_USCITA);
   }
   else printf("Il labirinto non ha un percorso di uscita\n");
}

void add(int *top, elemento item)
{
/* aggiunge un elemento nello stack */
   if(*top > MAX_STACK_SIZE-1) {
	 printf("\nStack pieno !\n");
	 return;
   }
   stack[++(*top)] = item;
}
elemento delet(int *top)
{
/* elimina un elemento dallo stack, se lo stack Š vuoto restituisce NULL */
   if(*top == -1) {
      fprintf(stderr, "\nStack vuoto !\n");
      exit(1);
   }
   return(stack[(*top)--]);
}
