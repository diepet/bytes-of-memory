/* 2.4 La matrice come tipo di dati astratto */

#include <stdio.h>

#define MAX_TERMINI 101

typedef struct {
		 int riga;
		 int col;
		 int valore;
	       } termine;

void trasponi(termine a[], termine b[]);
void trasp_rapida(termine a[], termine b[]);

void main()
{

}

void trasponi(termine a[], termine b[])
{
/* b Š posto uguale alla matrice trasposta di a */
   int n, i, j, bcorrente;

   n = a[0].valore;       /* numero totale di elementi */
   b[0].riga = a[0].col;  /* riga di b = colonna di a */
   b[0].col = a[0].riga;  /* colonna di b = riga di a */
   b[0].valore = n;
   if(n > 0) {      /* matrice non nulla */
       bcorrente = 1;
       for(i = 0; i < a[0].col; i++)
       /* trasposizione per colonne di a */
	  for(j = 1; j <= n; j++)
	  /* trova gli elementi nella colonna corrente */
	      if(a[j].col == i) {
   /* l'elemento Š nella colonna corrente, aggiungilo in b */
		  b[bcorrente].col = a[j].riga;
		  b[bcorrente].riga = a[j].col;
		  b[bcorrente].valore = a[j].valore;
		  bcorrente++;
	      }
   }
}

void trasp_rapida(termine a[], termine b[])
{
/* la matrice trasposta di a Š posta in b */
   int termini_riga[MAX_TERMINI], pos_iniziale[MAX_TERMINI];
   int i, j, num_col = a[0].col, num_termini = a[0].valore;

   b[0].riga = num_col; b[0].col = a[0].riga;
   b[0].valore = num_termini;
   if(num_termini > 0) {
      for(i = 0; i < num_col; i++)
	 termini_riga[i] = 0;
      for(i = 1; i <= num_termini; i++)
	 termini_riga[a[i].col]++;
      pos_iniziale[0] = 1;
      for(i = 1; i < num_col; i++)
	 pos_iniziale[i] = pos_iniziale[i-1] + termini_riga[i-1];
      for(i = 1; i <= num_termini; i++) {
	 j = pos_iniziale[a[i].col]++;
	 b[j].riga = a[i].col;  b[j].col = a[i].riga;
	 b[j].valore = a[i].valore;
      }
   }
}