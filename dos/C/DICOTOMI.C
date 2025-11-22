/*
   Questo programma esegue una ricerca dicotomica di un numero su un vettore
   di elementi casuali, visualizzando i vari confronti ed il loro numero

					Realizzato da Diego Pettisani - 1995
*/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>

#define N 16

main()
 {
  int gdriver = DETECT, gmode, errorcode;  /* variabili per grafica */
  int start, end;           /* posizione iniziale e finale massima  */
  int m, val;               /* media posizioni, valore da cercare   */
  int vett[N];              /* vettore numeri casuali */
  int i, j;                 /* indici */
  int swap;                 /* variabile di scambio */
  char string[5];           /* stringa di stampa */
  char buffer[5];           /* vettore di buffer */
  int x, y;                 /* posizione freccia */
  int cont, arrow[10];      /* contatore confronti, vettore confronti */

  start = 0;
  end = N-1;

  errorcode = registerbgidriver(EGAVGA_driver); /* registrazione driver */
  if (errorcode < 0)
   {
    printf("Graphics error: %s\n", grapherrormsg(errorcode));
    printf("Press any key to halt:");
    getch();
    return(0);
   }

  initgraph(&gdriver, &gmode, "graphic");    /* inizializzazione grafica */
  errorcode = graphresult();
  if (errorcode != grOk)
   {
      printf("Graphics error: %s\n", grapherrormsg(errorcode));
      printf("Press any key to halt:");
      getch();
      exit(1);
   }

  randomize();                      /* creazione e ordinamento vettore */
  for(i=0; i<N; i++)
    vett[i] = (rand() % 1000) + 1;
  for(i=0; i<N; i++)
   {
    for(j=i; j<N; j++)
     {
      if(vett[i] > vett[j])
       {
	swap = vett[j];
	vett[j] = vett[i];
	vett[i] = swap;
       }
     }
   }

  for(i=0; i<N; i++)              /* stampa tabella vettori */
   {
    rectangle(503, i*25, 553, (i*25)+25);
    sprintf(string, "%d ", vett[i]);
    outtextxy(517, (i*25)+10, string);
    sprintf(string, "%d ", i);
    outtextxy(480, (i*25)+10, string);
   }

  printf("RICERCA DICOTOMICA\n\n");
  printf("Quale numero vuoi cercare:");
  val = atoi (gets (buffer));            /* input valore */
  m = (start + end) /2;
  cont = 1;
  arrow[cont] = m;
  while(vett[m] != val && start < end)   /* ricerca dicotomica */
   {
    if(vett[m] > val)
      end = m-1;
    else
      start = m+1;
    m = (start + end) / 2;
    cont ++;
    arrow[cont] = m;
   }

  if(vett[m] == val)
   {
    printf("\nIl numero Š stato trovato nella posizione %d", m);
    x = 470;
    for(i=1; i<=cont; i++)         /* stampa frecce */
     {
      y = (arrow[i]*25)+13;
      moveto(x, y);
      lineto(x-30, y);
      moveto(x, y);
      lineto(x-10, y-10);
      moveto(x, y);
      lineto(x-10, y+10);
      sprintf(string, "%d ", i);
      outtextxy(425, (arrow[i]*25)+11, string);
     }
    printf("\nin %d confronti", cont);
   }
  else
    printf("\nIl numero non Š stato trovato");
  getch();
  closegraph();
 }